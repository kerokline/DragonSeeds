-- Record the packets that the sprite functions of LIBGS make.
--
-- The record is the expected result of `picture-test sort` (native/tests/picture_test.c).
-- It has no data from the disc: all arguments are invented. Run the script in PCSX-Redux
-- with no window:
--
--   DS_DISC=us DS_OUT=build/native/sort-us.txt pcsx-redux.exe -no-ui ^
--       -interpreter -debugger -fastboot -run -iso <cue> -dofile tools/native/sort_record.lua
--
-- At the first call of GsSortSprite, the script makes the game call the five functions again
-- with invented arguments (DS_CALLS times). Then the run ends. The lines of the record:
--
--   state POSITION OFX OFY H   the two halves of the position of LIBGS, and three
--                              registers of the GTE
--   sort NAME COUNT WORDS PACKET   one call: COUNT words of the object, and then the words
--                              of the packet with no tag. There are none for a hidden object

local ffi = require('ffi')
local bit = require('bit')

local DISCS = {
    us = {
        line = 0x800351E0, box = 0x80035360, poly = 0x80035440, sprite = 0x80035610, fast = 0x80035E30,
        position = 0x800972EC, work = 0x80097480,
    },
    jp = {
        line = 0x800337D8, box = 0x80033958, poly = 0x80033A38, sprite = 0x80033C08, fast = 0x80034428,
        position = 0x800958C0, work = 0x8008F574,
    },
}
local at = assert(DISCS[os.getenv('DS_DISC') or 'us'], 'DS_DISC must be us or jp')
local calls = tonumber(os.getenv('DS_CALLS') or '4000')
local out = assert(io.open(assert(os.getenv('DS_OUT'), 'DS_OUT must name a file'), 'w'))
local memory = ffi.cast('uint8_t*', PCSX.getMemPtr())

-- Free memory: the object, the table, its one entry, and the packet.
local OBJECT, TABLE, ENTRY, PACKET = 0x80140000, 0x80140100, 0x80140200, 0x80140300

local function place(address, kind)
    return ffi.cast(kind, memory + bit.band(address, 0x1FFFFF))
end
local function words(address, count)
    local from, text = place(address, 'uint32_t*'), {}
    for i = 0, count - 1 do
        text[#text + 1] = bit.tohex(from[i])
    end
    return table.concat(text, ' ')
end

local seed = 0x1998
local function random(count)
    seed = seed * 16807 % 0x7FFFFFFF
    return math.floor(seed / 0x80) % count
end
local function chance(count)
    return random(count) == 0
end
local function signed(limit)
    return random(limit * 2 + 1) - limit
end
local function anyWord()
    return bit.tobit(random(0x10000) * 0x10000 + random(0x10000))
end

-- ---- The objects ----

local function attribute()
    local value = anyWord()
    return chance(20) and value or bit.band(value, 0x7FFFFFFF) -- bit 31 hides the object
end
local function sprite()
    local word, half = place(OBJECT, 'uint32_t*'), place(OBJECT, 'int16_t*')
    local scales = { 0x1000, 0x800, 0x2000, 0x1800, 0 }
    word[0] = attribute()
    if chance(3) then
        word[0] = bit.band(word[0], 0xF73FFFFF) -- no reversed side
    end
    half[2], half[3] = signed(400), signed(300)
    half[4], half[5] = chance(20) and 0 or random(257), chance(20) and 0 or random(257)
    word[3], word[4], word[5] = anyWord(), anyWord(), anyWord()
    half[6] = random(32)
    half[8], half[9] = random(64) * 16, random(512)
    half[12], half[13] = signed(150), signed(150)
    for i = 14, 15 do
        local kind = random(6)
        half[i] = kind < 5 and scales[kind + 1] or signed(0x4000)
    end
    word[8] = chance(2) and 0 or signed(360) * 0x1000 + random(2) * random(0x1000)
    return 9
end
local function simple()
    local word, half = place(OBJECT, 'uint32_t*'), place(OBJECT, 'int16_t*')
    word[0], word[3] = attribute(), anyWord()
    for i = 2, 5 do
        half[i] = signed(1000)
    end
    return 4
end
local function polygon()
    local word = place(OBJECT, 'uint32_t*')
    local code = 0x20 + random(32)
    local corners = bit.band(code, 8) ~= 0 and 4 or 3
    local count = corners * (bit.band(code, 4) ~= 0 and 2 or 1) + (bit.band(code, 0x10) ~= 0 and corners or 1)
    for i = 1, count do
        word[i] = anyWord()
    end
    word[0] = bit.lshift(count, 24)
    word[1] = bit.bor(bit.band(word[1], 0xFFFFFF), bit.lshift(code, 24))
    return count + 1
end
local KINDS = {
    { 'sprite', sprite }, { 'sprite', sprite }, { 'sprite', sprite }, { 'fast', sprite },
    { 'box', simple }, { 'line', simple }, { 'poly', polygon },
}

-- ---- The run ----

local left, call, stop = calls, nil, false
local function finish(code, message)
    if not stop then
        stop = true
        if message then
            out:write('error ' .. message .. '\n')
        end
        out:close()
        PCSX.quit(code)
    end
end

-- Start one call. The return address and the stack are those of the call of the game.
local function start(gpr, back)
    local kind = KINDS[left % #KINDS + 1]
    local count = kind[2]()
    call = string.format('sort %s %x %s', kind[1], count, words(OBJECT, count))
    local list = place(TABLE, 'uint32_t*')
    list[0], list[1], list[2], list[3], list[4] = 0, ENTRY, 0, 0, ENTRY
    place(ENTRY, 'uint32_t*')[0] = 0xFFFFFF
    place(PACKET, 'uint32_t*')[0] = 0
    place(at.work, 'uint32_t*')[0] = PACKET
    gpr.a0, gpr.a1, gpr.a2, gpr.ra = OBJECT, TABLE, 0, back
    PCSX.getRegisters().pc = at[kind[1]]
end

SortRecordBreakpoints = {}
local function onAddress(address, work)
    SortRecordBreakpoints[#SortRecordBreakpoints + 1] = PCSX.addBreakpoint(address, 'Exec', 4, 'sort', function()
        local ok, message = pcall(work, PCSX.getRegisters().GPR.n)
        if not ok then
            finish(1, tostring(message))
        end
        return true
    end)
end

local started = false
onAddress(at.sprite, function(gpr)
    if started then
        return
    end
    started = true
    local back, control = tonumber(gpr.ra), PCSX.getRegisters().CP2C.r
    out:write(string.format('state %s %s %s %s\n', words(at.position, 1), bit.tohex(control[24]),
        bit.tohex(control[25]), bit.tohex(control[26])))
    onAddress(back, function(after)
        if stop then
            return
        end
        local size = bit.band(place(ENTRY, 'uint32_t*')[0], 0xFFFFFF) == 0xFFFFFF and 0 or
                         bit.rshift(place(PACKET, 'uint32_t*')[0], 24)
        local used = tonumber(place(at.work, 'uint32_t*')[0]) - PACKET
        if used ~= (size == 0 and 0 or size * 4 + 4) then
            error('the packet has a wrong size')
        end
        out:write(size == 0 and call .. '\n' or call .. ' ' .. words(PACKET + 4, size) .. '\n')
        left = left - 1
        if left == 0 then
            finish(0)
        else
            start(after, back)
        end
    end)
    start(gpr, back)
end)

local frames = 0
SortRecordListener = PCSX.Events.createEventListener('GPU::Vsync', function()
    frames = frames + 1
    if frames >= 3600 then
        finish(1, 'the run did not come to its end')
    end
end)
