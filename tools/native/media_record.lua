-- Record what the player sees and hears in a run of the game, pass by pass.
--
-- tools/native/media.py compares the record with a file of the native program (--media).
-- tools/native/media_run.py makes the two and compares them. The record holds pictures from the
-- disc of the player, so keep it in build/ (CLAUDE.md, rule 1). To run only this script, use
-- PCSX-Redux with no window, and with a settings folder that has the controllers and the cards:
--
--   DS_DISC=us DS_INPUT=native/tests/menus-us.txt DS_OUT=build/native/menus-us.emu ^
--       pcsx-redux.exe -no-ui -interpreter -debugger -fastboot -run ^
--       -portable <settings folder> -iso <cue> -dofile tools/native/media_record.lua ^
--       -wavdump build/native/menus-us.emu.wav
--
-- The buttons come from the file DS_INPUT (tools/native/input_file.lua), and the run ends at
-- its "end" line. DS_PASSES is FIRST-LAST/STEP and selects the passes with a picture. The
-- default is 1-999999/50. DS_FRAMES (90000) is the limit of the run.
--
-- native/platform/media_file.h tells the form of the file, and the rules of the hash.
local ffi = require('ffi')
local bit = require('bit')
local band, bor, bxor, rol, rshift, lshift = bit.band, bit.bor, bit.bxor, bit.rol, bit.rshift, bit.lshift

-- list and control start a list of GPU packets and write to the control port. The others are
-- functions of the library.
local DISCS = {
    us = {
        PadGetState = 0x8004E48C, control = 0x800489CC, list = 0x80048A44, LoadImage = 0x80046F18, DsMix = 0x800330D0,
        SsInit = 0x8001FFE0, SsSetTickMode = 0x80025210, SsStart2 = 0x80023EA0, SsVabOpenHead = 0x8002B180,
        SsVabTransBody = 0x8002B940, SsVabClose = 0x8002AD80, SsSeqOpen = 0x80020FC0, SsSeqClose = 0x8001FA5C,
        SsSeqPlay = 0x80023550, SsSeqPause = 0x800234FC, SsSeqReplay = 0x8002370C, SsSeqSetVol = 0x80025480,
        SsSeqSetCrescendo = 0x8001FB50, SsSeqSetDecrescendo = 0x8001FD14, SsSetMVol = 0x80023880,
        SsSetSerialVol = 0x80024EE0, SsVoKeyOn = 0x800253A0, SsVoKeyOff = 0x80025360, SsUtAllKeyOff = 0x80025840,
        SsUtSetReverbType = 0x80026F50, SsUtSetReverbDepth = 0x80026EC0, SsUtReverbOn = 0x80027130,
        SsSetMono = 0x8002AD60, SsSetStereo = 0x8002AD70,
    },
    jp = {
        PadGetState = 0x8004CB04, control = 0x80046FC4, list = 0x8004703C, LoadImage = 0x80045510, DsMix = 0x80031708,
        SsInit = 0x8001E158, SsSetTickMode = 0x80023638, SsStart2 = 0x80021E28, SsVabOpenHead = 0x80029AF8,
        SsVabTransBody = 0x8002A228, SsVabClose = 0x800296F8, SsSeqOpen = 0x8001EE78, SsSeqClose = 0x8001DC34,
        SsSeqPlay = 0x800214D8, SsSeqPause = 0x80021484, SsSeqReplay = 0x80021694, SsSeqSetVol = 0x800238A8,
        SsSeqSetCrescendo = 0x8001DDB8, SsSeqSetDecrescendo = 0x8001DF4C, SsSetMVol = 0x80021808,
        SsSetSerialVol = 0x80023308, SsVoKeyOn = 0x800237C8, SsVoKeyOff = 0x80023788, SsUtAllKeyOff = 0x80023CE8,
        SsUtSetReverbType = 0x80025798, SsUtSetReverbDepth = 0x80025708, SsUtReverbOn = 0x80025978,
        SsSetMono = 0x800296D8, SsSetStereo = 0x800296E8,
    },
}
-- The arguments that the compare uses: s is 16 bits with a sign, x is 16 bits in hexadecimal,
-- b is 4 bytes in memory, and - is not in the text. The text is the start of the line that the
-- native program writes for the same call.
local CALLS = {
    DsMix = 'b', SsInit = '', SsSetTickMode = 's', SsStart2 = '', SsVabOpenHead = '-s', SsVabTransBody = '-s',
    SsVabClose = 's', SsSeqOpen = '-s', SsSeqClose = 's', SsSeqPlay = 'sss', SsSeqPause = 's', SsSeqReplay = 's',
    SsSeqSetVol = 'sss', SsSeqSetCrescendo = 'sss', SsSeqSetDecrescendo = 'sss', SsSetMVol = 'ss',
    SsSetSerialVol = 'sss', SsVoKeyOn = 'xxss', SsVoKeyOff = 'xx', SsUtAllKeyOff = 's', SsUtSetReverbType = 's',
    SsUtSetReverbDepth = 'ss', SsUtReverbOn = '', SsSetMono = '', SsSetStereo = '',
}
local CYCLES_IN_SAMPLE = 768 -- 33,868,800 cycles and 44,100 samples in a second
local BUFFER_LINES, MOVIE_WIDTH, HASH_START, LIST_END, NEAR = 240, 24, 0x1998, 0xFFFFFF, 2

local disc = os.getenv('DS_DISC') or 'us'
local at = assert(DISCS[disc], 'DS_DISC must be us or jp')
local first, last, step = (os.getenv('DS_PASSES') or '1-999999/50'):match('^(%d+)-(%d+)/(%d+)$')
first, last, step = tonumber(first), tonumber(last), tonumber(step)
assert(first and first > 0 and last >= first and step > 0, 'DS_PASSES must be FIRST-LAST/STEP')
local frameLimit = tonumber(os.getenv('DS_FRAMES') or '90000')
local input = dofile('tools/native/input_file.lua')(assert(os.getenv('DS_INPUT'), 'DS_INPUT must name a file'))
local out = assert(io.open(assert(os.getenv('DS_OUT'), 'DS_OUT must name a file'), 'wb'))
local memory = ffi.cast('uint8_t*', PCSX.getMemPtr())

local function number(value)
    return string.char(band(value, 0xFF), band(rshift(value, 8), 0xFF), band(rshift(value, 16), 0xFF),
        band(rshift(value, 24), 0xFF))
end
local function now()
    local sample = tonumber(PCSX.getCPUCycles() / CYCLES_IN_SAMPLE)
    return number(sample % 0x100000000) .. number(math.floor(sample / 0x100000000))
end
local function words(address)
    return ffi.cast('uint32_t*', memory + band(address, 0x1FFFFF))
end

-- ---- The hash of the GPU words, as in native/platform/media_file.c ----

local function mix(hash, word)
    return bit.tobit(rol(bxor(hash, word), 13) * 5 + 0xE6546B64)
end

local function commandLength(word)
    local code = rshift(word, 24)
    local kind, textured = rshift(code, 5), band(rshift(code, 2), 1)
    if kind == 0 then
        return code == 2 and 3 or 1
    elseif kind == 1 then
        local corners = band(code, 8) ~= 0 and 4 or 3
        return 1 + corners * (1 + textured) + (band(code, 0x10) ~= 0 and corners - 1 or 0)
    elseif kind == 2 then
        return band(code, 8) ~= 0 and 0 or band(code, 0x10) ~= 0 and 4 or 3
    elseif kind == 3 then
        return 2 + textured + (band(code, 0x18) == 0 and 1 or 0)
    elseif kind == 4 then
        return 4
    elseif kind == 7 then
        return 1
    end
    return 3
end

local function lineInBuffer(word, shift, mask)
    local line = band(rshift(word, shift), mask)
    return bor(band(word, bit.bnot(lshift(mask, shift))), lshift(line % BUFFER_LINES, shift))
end

local listHash, listWords, loadHash, loads = HASH_START, 0, HASH_START, 0
local command, place, length = 0, 0, 0

local function cleanWord(word)
    local code = rshift(command, 24)
    local kind = rshift(code, 5)
    if kind == 1 then
        if band(code, 4) ~= 0 then
            local shaded = band(code, 0x10) ~= 0
            local size, corner = shaded and 3 or 2, shaded and place or place - 1
            if corner >= size * 2 and corner % size == size - 1 then
                return band(word, 0xFFFF)
            end
        end
    elseif code == 0xE3 or code == 0xE4 then
        return lineInBuffer(word, 10, 0x3FF)
    elseif code == 0xE5 then
        return lineInBuffer(word, 11, 0x7FF)
    elseif (code == 2 and place == 1) or (kind == 4 and (place == 1 or place == 2)) then
        return lineInBuffer(word, 16, 0x1FF)
    end
    return word
end

local function addWord(word)
    if place == 0 then
        command, length = word, commandLength(word)
        assert(rshift(word, 29) ~= 5 and rshift(word, 29) ~= 6, 'a list has a copy to or from the VRAM')
    end
    if command ~= 0x01000000 then
        listHash = mix(listHash, cleanWord(word))
        listWords = listWords + 1
    end
    place = place + 1
    if length == 0 then
        if place > 2 and band(word, 0xF000F000) == 0x50005000 then
            place = 0
        end
    elseif place == length then
        place = 0
    end
end

local function addList(address)
    for _ = 1, 100000 do
        local packet = words(address)
        local tag = packet[0]
        for i = 1, rshift(tag, 24) do
            addWord(bit.tobit(packet[i]))
        end
        address = band(tag, LIST_END)
        if address == LIST_END then
            return
        end
    end
    error('a list of GPU packets does not end')
end

local function addImage(rect, data)
    rect = ffi.cast('int16_t*', words(rect))
    -- The library makes the size smaller in the same way.
    local width, height = math.max(0, math.min(rect[2], 1024)), math.max(0, math.min(rect[3], 512))
    if width * height == 0 then
        return
    end
    loads = loads + 1
    loadHash = mix(loadHash, bor(lshift(rect[1], 16), band(rect[0], 0xFFFF)))
    loadHash = mix(loadHash, bor(lshift(height, 16), width))
    if width == MOVIE_WIDTH and height == BUFFER_LINES then
        return
    end
    local from = words(data)
    for i = 0, math.floor((width * height + 1) / 2) - 1 do
        loadHash = mix(loadHash, bit.tobit(from[i]))
    end
end

-- ---- The record ----

local isOn = 0
local function writePicture(pass)
    local shot = PCSX.GPU.takeScreenShot()
    local bits = shot.bpp == ffi.C.BPP_24 and 24 or 16
    local size = shot.width * shot.height * bits / 8
    out:write('PICT', number(pass), number(isOn), number(shot.width), number(shot.height), number(bits),
        ffi.string(shot.data.data, size))
end

local function writePass(pass)
    out:write('PASS', number(pass), now(), number(listHash), number(listWords), number(loadHash), number(loads))
    listHash, listWords, loadHash, loads = HASH_START, 0, HASH_START, 0
    for near = math.max(1, pass - NEAR), pass + NEAR do
        if near >= first and near <= last and (near - first) % step == 0 then
            writePicture(pass)
            return
        end
    end
end

local function callText(name, form, gpr)
    local registers, text = { gpr.a0, gpr.a1, gpr.a2, gpr.a3 }, {}
    for i = 1, #form do
        local kind, value = form:sub(i, i), tonumber(registers[i])
        if kind == 's' then
            text[#text + 1] = tostring(bit.arshift(lshift(value, 16), 16))
        elseif kind == 'x' then
            text[#text + 1] = string.format('0x%X', band(value, 0xFFFF))
        elseif kind == 'b' then
            local bytes = ffi.cast('uint8_t*', words(value))
            for k = 0, 3 do
                text[#text + 1] = tostring(bytes[k])
            end
        end
    end
    return name .. '(' .. table.concat(text, ', ') .. ')'
end

local done = false
local function stop(code, message)
    if done then
        return
    end
    done = true
    if message then
        print('media_record: ' .. message)
    end
    out:close()
    PCSX.quit(code)
end

-- A breakpoint and a listener end when Lua frees them, so they stay in globals.
MediaRecordBreakpoints = {}
local function onAddress(address, work)
    MediaRecordBreakpoints[#MediaRecordBreakpoints + 1] = PCSX.addBreakpoint(address, 'Exec', 4, 'media', function()
        if not done then
            local ok, message = pcall(work, PCSX.getRegisters().GPR.n)
            if not ok then
                stop(1, tostring(message))
            end
        end
        return true
    end)
end

out:write('DSMEDIA1', disc, '\0\0', 'emu\0')
onAddress(at.control, function(gpr)
    local word = tonumber(gpr.a0)
    if rshift(word, 24) == 3 then
        isOn = 1 - band(word, 1)
    end
end)
onAddress(at.list, function(gpr) addList(tonumber(gpr.a0)) end)
onAddress(at.LoadImage, function(gpr) addImage(tonumber(gpr.a0), tonumber(gpr.a1)) end)
for name, form in pairs(CALLS) do
    onAddress(at[name], function(gpr)
        local text = callText(name, form, gpr)
        out:write('CALL', now(), number(#text), text)
    end)
end
onAddress(at.PadGetState, function(gpr)
    if tonumber(gpr.a0) == 0 then
        local ended = input.pass()
        writePass(input.passes)
        if ended then
            out:write('ENDS')
            stop(0)
        end
    end
end)

local frames = 0
MediaRecordListener = PCSX.Events.createEventListener('GPU::Vsync', function()
    frames = frames + 1
    if frames >= frameLimit then
        stop(1, 'the run did not come to its end in ' .. frames .. ' frames')
    end
end)
