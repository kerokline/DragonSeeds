-- Record what the GPU of the emulator draws for invented commands.
--
-- The record is the expected result of `picture-test draw` (native/tests/picture_test.c).
-- It has no picture from the disc: the script fills the VRAM with invented pixels. Run it
-- in PCSX-Redux with no window:
--
--   DS_DISC=us DS_SEED=1 DS_OUT=build/native/gpu-1.txt pcsx-redux.exe -no-ui ^
--       -interpreter -debugger -fastboot -run -iso <cue> -dofile tools/native/gpu_record.lua
--
-- The script waits for the first list of packets that the game sends after its call of
-- DsInit. It gives the GPU its own list in place of that one. At the next call for the GPU
-- it writes the VRAM, and the run ends.
--
-- The columns 0 to 767 of the VRAM have 384 cells of 32 x 32 pixels. Each cell gets one
-- command. The columns 768 to 1023 have the texture, with 256 lines. The lines of the record:
--
--   setup WORDS        the words that fill the VRAM and set the GPU
--   draw KIND WORDS    the words for one cell. The cells go from the left to the right, and
--                      then down
--   end Y WORDS        one line of the VRAM at the end. Each pixel has four digits

local ffi = require('ffi')
local bit = require('bit')

local DISCS = {
    us = { list = 0x80048A44, LoadImage = 0x80046F18, DsInit = 0x800311F0 },
    jp = { list = 0x8004703C, LoadImage = 0x80045510, DsInit = 0x8002F988 },
}
local at = assert(DISCS[os.getenv('DS_DISC') or 'us'], 'DS_DISC must be us or jp')
local out = assert(io.open(assert(os.getenv('DS_OUT'), 'DS_OUT must name a file'), 'w'))
local memory = ffi.cast('uint8_t*', PCSX.getMemPtr())

local LIST = 0x80140000 -- free memory: the game loads nothing here before the main loop
local LIST_END = 0xFFFFFF
local CELL, COLUMNS, ROWS, TEXTURE_X = 32, 24, 16, 768

local seed = 0x1998 + tonumber(os.getenv('DS_SEED') or '1') * 7919
local function random(count)
    seed = seed * 16807 % 0x7FFFFFFF
    return math.floor(seed / 0x80) % count
end
local function chance(count)
    return random(count) == 0
end

-- ---- The list of packets ----

local nextPacket, lastTag = LIST, nil
local function word(address)
    return ffi.cast('uint32_t*', memory + bit.band(address, 0x1FFFFF))
end
-- Bits above 32 are lost, and Lua numbers of the bit library can be negative.
local function send(name, words)
    local text = { name }
    for first = 1, #words, 15 do
        local count = math.min(15, #words - first + 1)
        if lastTag then
            word(lastTag)[0] = bit.bor(word(lastTag)[0], bit.band(nextPacket, 0xFFFFFF))
        end
        lastTag = nextPacket
        word(nextPacket)[0] = bit.lshift(count, 24)
        for i = 0, count - 1 do
            local value = bit.tobit(words[first + i])
            word(nextPacket + 4 + i * 4)[0] = value
            text[#text + 1] = bit.tohex(value)
        end
        nextPacket = nextPacket + 4 + count * 4
    end
    out:write(table.concat(text, ' ') .. '\n')
end

-- ---- The commands ----

local function pair(low, high)
    return bit.bor(bit.band(low, 0xFFFF), bit.lshift(high, 16))
end
local function color(limit)
    return random(limit) + random(limit) * 0x100 + random(limit) * 0x10000
end
-- A place near the cell. Some places are far away, so that the size limits are used.
local function place()
    if chance(40) then
        return pair(random(2048) - 1024, random(2048) - 1024)
    end
    return pair(random(56) - 12, random(56) - 12)
end
-- The page of the texture: 4, 8 or 15 bits for each pixel.
local function page(mix)
    return TEXTURE_X / 64 + mix * 0x20 + random(3) * 0x80
end
-- The place of the colors. The 256 colors of 8 bits must end before the last column.
local function clut(pageWord)
    return random(256) * 64 + TEXTURE_X / 16 + (bit.band(pageWord, 0x180) == 0 and random(16) or 0)
end

-- KIND: a kind with the name open-* is one that the native model draws in another way than
-- the emulator (docs/native-plan.md). The kinds near-* have slopes that are not exact
-- numbers. The emulator rounds some of those in another way.
local KINDS = {
    'flat', 'near-shaded', 'near-textured', 'near-raw', 'near-both', 'panel', 'box', 'sprite', 'line',
    'large', 'open-dither', 'open-line', 'open-mix', 'open-both',
}
local function polygon(words, kind, transparent, pageWord)
    local textured = kind ~= 'flat' and kind ~= 'near-shaded'
    local shaded = kind == 'near-shaded' or kind == 'near-both' or kind == 'open-both'
    local quad = chance(2)
    local limit = 0x100
    local code = 0x20 + (shaded and 0x10 or 0) + (quad and 8 or 0) + (textured and 4 or 0) +
                     (transparent and 2 or 0) + (kind == 'near-raw' and 1 or 0)
    local clutWord = clut(pageWord)
    for i = 0, quad and 3 or 2 do
        if i == 0 then
            words[#words + 1] = code * 0x1000000 + color(limit)
        elseif shaded then
            words[#words + 1] = color(limit)
        end
        words[#words + 1] = place()
        if textured then
            local high = i == 0 and clutWord or i == 1 and pageWord or 0
            words[#words + 1] = pair(random(0x10000), high)
        end
    end
end

-- A panel: a polygon with four right angles, as GsSortSprite makes it. Its size in the
-- texture is 1, 2 or 1/2 times its size on the screen, in each direction. So each slope is
-- an exact number.
local function panel(words, transparent, pageWord)
    local raw = transparent or chance(2)
    local left, top = random(24) - 8, random(24) - 8
    local width, height = (random(12) + 1) * 2, (random(12) + 1) * 2
    local scales = { 0.5, 1, 2 }
    local u0, v0 = random(150) + 50, random(150) + 50
    local u1 = u0 + width * scales[random(3) + 1] * (chance(2) and -1 or 1)
    local v1 = v0 + height * scales[random(3) + 1] * (chance(2) and -1 or 1)
    words[#words + 1] = (0x2C + (transparent and 2 or 0) + (raw and 1 or 0)) * 0x1000000 + color(0x100)
    for i = 0, 3 do
        local right, low = i % 2 == 1, i >= 2
        words[#words + 1] = pair(right and left + width or left, low and top + height or top)
        words[#words + 1] = pair((right and u1 or u0) + (low and v1 or v0) * 0x100,
            i == 0 and clut(pageWord) or i == 1 and pageWord or 0)
    end
end

local function command(kind, cell)
    local x, y = cell % COLUMNS * CELL, math.floor(cell / COLUMNS) * CELL
    local transparent, mix = chance(2), random(4)
    local dither = (kind == 'near-shaded' and chance(2)) or kind == 'near-both' or kind == 'open-dither' or
                       kind == 'open-line'
    -- A texture with a color, with no dither, and that mixes: the emulator mixes before it
    -- drops the low bits, so this is a kind of its own.
    if kind == 'open-mix' then
        transparent = true
    elseif kind == 'near-textured' or kind == 'open-both' then
        transparent = false
    end
    local pageWord = page(mix)
    local words = {
        0xE3000000 + y * 0x400 + x, 0xE4000000 + (y + CELL - 1) * 0x400 + x + CELL - 1,
        0xE5000000 + y * 0x800 + x, 0xE1000400 + pageWord + (dither and 0x200 or 0),
        chance(3) and 0xE2000000 + random(0x100000) or 0xE2000000, 0xE6000000 + (chance(3) and random(4) or 0),
    }
    if kind == 'panel' then
        panel(words, transparent, pageWord)
    elseif kind == 'box' or kind == 'sprite' or kind == 'large' or kind == 'open-mix' then
        local textured = kind == 'sprite' or kind == 'open-mix'
        local size = kind == 'large' and 0 or random(4)
        local raw = kind == 'sprite' and (transparent or chance(3))
        local limit = 0x100
        words[#words + 1] = (0x60 + size * 8 + (textured and 4 or 0) + (transparent and 2 or 0) + (raw and 1 or 0)) *
                                0x1000000 + color(limit)
        words[#words + 1] = place()
        if textured then
            words[#words + 1] = pair(random(0x10000), clut(pageWord))
        end
        if size == 0 then
            words[#words + 1] = kind == 'large' and pair(random(0x10000), random(0x10000)) or
                                    pair(random(48), random(48))
        end
    elseif kind == 'line' or kind == 'open-line' then
        local shaded = chance(2)
        words[#words + 1] = (0x40 + (shaded and 0x10 or 0) + (transparent and 2 or 0)) * 0x1000000 + color(0x100)
        words[#words + 1] = place()
        if shaded then
            words[#words + 1] = color(0x100)
        end
        words[#words + 1] = place()
    elseif kind == 'open-dither' then
        polygon(words, 'near-textured', transparent, pageWord)
    else
        polygon(words, kind, transparent, pageWord)
    end
    send('draw ' .. kind, words)
end

local function makeList()
    -- The texture: 256 x 256 pixels. One pixel of eight is 0.
    local words = { 0xE3000000, 0xE407FFFF, 0xE5000000, 0xE6000000, 0xA0000000, pair(TEXTURE_X, 0), pair(256, 256) }
    for _ = 1, 256 * 256 / 2 do
        words[#words + 1] = pair(chance(8) and 0 or random(0x10000), chance(8) and 0 or random(0x10000))
    end
    -- Each cell gets a part of it as its first picture.
    for cell = 0, COLUMNS * ROWS - 1 do
        words[#words + 1] = 0x80000000
        words[#words + 1] = pair(TEXTURE_X + random(96), random(224))
        words[#words + 1] = pair(cell % COLUMNS * CELL, math.floor(cell / COLUMNS) * CELL)
        words[#words + 1] = pair(CELL, CELL)
    end
    send('setup', words)
    for cell = 0, COLUMNS * ROWS - 1 do
        command(KINDS[cell % #KINDS + 1], cell)
    end
    word(lastTag)[0] = bit.bor(word(lastTag)[0], LIST_END)
end

-- ---- The run ----

-- A breakpoint and a listener end when Lua frees them, so they stay in globals.
GpuRecordBreakpoints = {}
local function onAddress(address, work)
    GpuRecordBreakpoints[#GpuRecordBreakpoints + 1] = PCSX.addBreakpoint(address, 'Exec', 4, 'gpu', function()
        local ok, message = pcall(work, PCSX.getRegisters().GPR.n)
        if not ok then
            out:write('error ' .. tostring(message) .. '\n')
            out:close()
            PCSX.quit(1)
        end
        return true
    end)
end

local ready, sent, done = false, false, false
local function finish()
    if not sent or done then
        return
    end
    done = true
    local data = PCSX.GPU.getVRAM()
    local pixels = ffi.cast('uint16_t*', data.data)
    for y = 0, 511 do
        local text = {}
        for x = 0, 1023 do
            text[#text + 1] = string.format('%04x', pixels[y * 1024 + x])
        end
        out:write(string.format('end %x %s\n', y, table.concat(text)))
    end
    out:close()
    PCSX.quit(0)
end
onAddress(at.DsInit, function() ready = true end)
onAddress(at.LoadImage, finish)
onAddress(at.list, function(gpr)
    if ready and not sent then
        makeList()
        gpr.a0 = LIST
        sent = true
    else
        finish()
    end
end)

local frames = 0
GpuRecordListener = PCSX.Events.createEventListener('GPU::Vsync', function()
    frames = frames + 1
    if frames >= 3600 and not done then
        done = true
        out:write('error the run did not come to its end\n')
        out:close()
        PCSX.quit(1)
    end
end)
