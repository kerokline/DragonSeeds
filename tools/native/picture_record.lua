-- Record what the picture library does from the boot to the first main loop.
--
-- The record is the expected result of the check of the native functions
-- (native/tests/picture_test.c). It holds pictures from the disc of the player,
-- so keep it in build/ (CLAUDE.md, rule 1). Run the script in PCSX-Redux with no
-- window:
--
--   DS_DISC=us DS_OUT=build/native/picture-us.txt pcsx-redux.exe -no-ui ^
--       -interpreter -debugger -fastboot -run -iso <cue> ^
--       -dofile tools/native/picture_record.lua -logfile build/native/picture-us.log
--
-- The script presses no button, except with DS_END=title and DS_END=input. At the first call of GsSetRefView2, and at the
-- first call of GsSetFlatLight, it makes the game call the function again with
-- invented arguments (DS_CALLS times). The real call comes last, so the state
-- after it is the state of the game. The run ends at the first pass of the main
-- loop. It takes less than one minute.
--
-- With DS_END=overlay, the script makes no extra calls, and the run goes on to the first
-- load of an overlay. With DS_END=movie, it goes on through that load to the first
-- function of the logo movie. With DS_END=loading, it goes on through the movie to
-- the first Load_DrawNowLoading after it. With DS_END=prologue, it goes on to the call
-- number DS_PASSES (300) of Prologue_Run, which comes after the movie. With DS_END=title, the
-- script holds the start button from the call number 100 of Prologue_Run to the first call of
-- Title_Run, and the run ends at the call number DS_PASSES of Title_Run. With DS_START=no too, it
-- holds no button, so the prologue comes to its own end. That run takes some minutes and needs
-- DS_FRAMES=12000.
-- With DS_END=input, the script presses the buttons of the file DS_INPUT
-- (tools/native/input_file.lua), and the run ends at the "end" line of that file.
-- tools/native/gpulog.py compares such a record with the native program, and picture-test
-- replay draws it again.
--
-- Each line of the record has a name and numbers in hexadecimal:
--
--   start Y WORDS      one line of the VRAM that is not all zero, before the first
--                      command. Each pixel has four digits.
--   control WORD       a write to the control port of the GPU (GP1)
--   list WORDS         the words of one list of GPU packets, with no tags
--   view VIEW RESULT LS WS  GsSetRefView2: the 7 words of the view, the result, and
--                      the two matrices that it writes
--   light ID LIGHT RESULT DIRECTION COLOR  GsSetFlatLight: the 4 words of the light,
--                      the result, and the two matrices that it writes
--   state NAME BYTES   an object of the library when the game calls DsInit
--   gte WORDS          the 32 control registers of the GTE at the same time
--   codes COUNT HASH   the codes of one movie frame when the game gives them to the
--                      decoder: the number of words after the first one, and a checksum
--   load X Y W H WORDS one call of LoadImage
--   end Y WORDS        one line of the VRAM at the end
--   overlay ADDRESS    the load of an overlay (DS_END=overlay only)
--   prologue PASSES, title PASSES, input PASSES  the end of a record with that DS_END

local ffi = require('ffi')
local bit = require('bit')

-- The addresses of the library (config/symbol_addrs.us.txt and .jp.txt, and
-- config/data-map.txt). control and list are the functions of LIBGPU that write to
-- the control port and that start a list.
local DISCS = {
    us = {
        ResetGraph = 0x800468F0, control = 0x800489CC, list = 0x80048A44, LoadImage = 0x80046F18,
        File_Load = 0x800168F4, overlay = 0x8009D718, Movie_Start = 0x800A8330, DecDCTin = 0x800A8C80,
        Load_DrawNowLoading = 0x80014A8C, PadGetState = 0x8004E48C, Title_Run = 0x8009E3A4, Prologue_Run = 0x800A718C,
        GsSetRefView2 = 0x80037F40, GsSetFlatLight = 0x80037320, DsInit = 0x800311F0,
        env = 0x80097278, disp = 0x800972D8, bufferX = 0x80097260, bufferY = 0x80097264,
        packetX = 0x80097268, packetY = 0x8009726C, origin = 0x80097270, position = 0x800972EC,
        clip = 0x800972F0, count = 0x800972F8, active = 0x800972FC, gpuOffset = 0x800972FE,
        width = 0x80097380, height = 0x80097384, lightMode = 0x8009738C,
        direction = 0x80097398, color = 0x800973B8, ls = 0x800973E8, identity = 0x80097408,
        ws = 0x80097428, aspect = 0x80097448,
    },
    jp = {
        ResetGraph = 0x80044EE8, control = 0x80046FC4, list = 0x8004703C, LoadImage = 0x80045510,
        File_Load = 0x80015050, overlay = 0x8009BB38, Movie_Start = 0x800A64B8, DecDCTin = 0x800A6DE0,
        Load_DrawNowLoading = 0x80013864, PadGetState = 0x8004CB04, Title_Run = 0x8009CA14, Prologue_Run = 0x800A52C8,
        GsSetRefView2 = 0x80036538, GsSetFlatLight = 0x80035918, DsInit = 0x8002F988,
        env = 0x80093198, disp = 0x80093208, bufferX = 0x80060374, bufferY = 0x80060378,
        packetX = 0x8008E80C, packetY = 0x8008E810, origin = 0x8008F4AC, position = 0x800958C0,
        clip = 0x80097E58, count = 0x8009B954, active = 0x8009B958, gpuOffset = 0x8009B96C,
        width = 0x80095974, height = 0x800959B4, lightMode = 0x8009AF78,
        direction = 0x800920C0, color = 0x800958E0, ls = 0x8008F590, identity = 0x800959C0,
        ws = 0x80095D30, aspect = 0x80097E30,
    },
}
-- The objects of a state line, and their sizes.
local STATE = {
    { 'env', 0x5C }, { 'disp', 0x14 }, { 'bufferX', 4 }, { 'bufferY', 4 }, { 'packetX', 4 },
    { 'packetY', 4 }, { 'origin', 4 }, { 'position', 4 }, { 'clip', 8 }, { 'count', 4 },
    { 'active', 2 }, { 'gpuOffset', 2 }, { 'width', 4 }, { 'height', 4 }, { 'lightMode', 4 },
    { 'direction', 0x20 }, { 'color', 0x20 }, { 'ls', 0x20 }, { 'identity', 0x20 },
    { 'ws', 0x20 }, { 'aspect', 0x20 },
}
-- The `jr $ra` of the two functions, and the stack that its delay slot frees.
local VIEW_END, VIEW_STACK = 0x3C8, 0xC0
local LIGHT_END, LIGHT_STACK = 0x4B0, 0x90
local LIST_END = 0xFFFFFF

local at = assert(DISCS[os.getenv('DS_DISC') or 'us'], 'DS_DISC must be us or jp')
local toMovie = os.getenv('DS_END') == 'movie'
local toTitle = os.getenv('DS_END') == 'title'
local toPrologue = os.getenv('DS_END') == 'prologue'
local toInputEnd = os.getenv('DS_END') == 'input'
local toLoading = toInputEnd or toTitle or toPrologue or os.getenv('DS_END') == 'loading'
local toOverlay = toMovie or toLoading or os.getenv('DS_END') == 'overlay'
local extraCalls = toOverlay and 0 or tonumber(os.getenv('DS_CALLS') or '2000')
local frameLimit = tonumber(os.getenv('DS_FRAMES') or '3600')
local out = assert(io.open(assert(os.getenv('DS_OUT'), 'DS_OUT must name a file'), 'w'))
local memory = ffi.cast('uint8_t*', PCSX.getMemPtr())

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

local function bytes(address, count)
    local from, text = place(address, 'uint8_t*'), {}
    for i = 0, count - 1 do
        text[#text + 1] = string.format('%02x', from[i])
    end
    return table.concat(text)
end

local function writeVram(name)
    local data = PCSX.GPU.getVRAM()
    local pixels = ffi.cast('uint16_t*', data.data)
    for y = 0, 511 do
        local text, used = {}, false
        for x = 0, 1023 do
            local pixel = pixels[y * 1024 + x]
            used = used or pixel ~= 0
            text[#text + 1] = string.format('%04x', pixel)
        end
        if used then
            out:write(string.format('%s %x %s\n', name, y, table.concat(text)))
        end
    end
end

-- Invented numbers: the same in each run. The product stays below 2^53, because Lua
-- numbers have no more bits.
local seed = 0x1998
local function random()
    seed = seed * 16807 % 0x7FFFFFFF
    return math.floor(seed / 0x80)
end
-- A number with a sign and at most LIMIT bits. Small numbers are as frequent as
-- large ones.
local function randomSigned(limit)
    local size = random() % (limit + 1)
    local value = (random() % 0x10000 * 0x10000 + random() % 0x10000) % 2 ^ size
    return random() % 2 == 0 and value or -value
end

-- A breakpoint and a listener end when Lua frees them, so they stay in globals.
PictureRecordBreakpoints = {}
local function onAddress(address, work)
    PictureRecordBreakpoints[#PictureRecordBreakpoints + 1] = PCSX.addBreakpoint(address, 'Exec', 4, 'picture',
        function()
            local ok, message = pcall(work, PCSX.getRegisters().GPR.n)
            if not ok then
                out:write('error ' .. tostring(message) .. '\n')
                out:close()
                PCSX.quit(1)
            end
            return true
        end)
end

local function finish()
    out:close()
    PCSX.quit(0)
end

-- Run a function again with invented arguments. BEGIN and END are its first
-- instruction and its `jr $ra`. invent() writes the arguments. The last call has
-- the arguments of the game again.
--
-- The breakpoint at BEGIN does not stop a call that starts here with a write to the
-- PC. So the breakpoint at END prepares the next call.
local function repeatCalls(begin, finishAt, stack, size, invent, report)
    local left, saved, a0, a1, a2
    local function prepare(gpr)
        if left > 0 then
            invent(gpr, place(a2, 'int32_t*'))
        else
            ffi.copy(place(a2, 'uint8_t*'), saved, size.bytes)
        end
        report.begin(gpr, size.pointer(gpr))
    end
    onAddress(begin, function(gpr)
        if left == nil then
            left = extraCalls
            a0, a1, a2 = gpr.a0, gpr.a1, size.pointer(gpr)
            saved = ffi.string(place(a2, 'uint8_t*'), size.bytes)
            prepare(gpr)
        elseif left == 0 then
            report.begin(gpr, size.pointer(gpr))
        end
    end)
    onAddress(finishAt, function(gpr)
        report.finish(gpr)
        if left > 0 then
            left = left - 1
            gpr.sp = gpr.sp + stack
            gpr.a0, gpr.a1 = a0, a1
            prepare(gpr)
            PCSX.getRegisters().pc = begin
        end
    end)
end

-- True if the library can find the length of a view. It makes the six numbers smaller
-- than 2^15, and then it adds three squares. If the sum has more than 31 bits,
-- SquareRoot0 reads a place outside its table, so there is no result to compare.
local function hasLength(view)
    local largest, shift, sum = 0, 1, 0
    for i = 0, 5 do
        largest = math.max(largest, math.abs(view[i]))
    end
    while largest / shift >= 0x8000 do
        shift = shift * 2
    end
    for i = 0, 2 do
        sum = sum + (math.floor(view[i + 3] / shift) - math.floor(view[i] / shift)) ^ 2
    end
    return sum < 0x80000000
end

local mainLoop, call = false, nil
repeatCalls(at.GsSetRefView2, at.GsSetRefView2 + VIEW_END, VIEW_STACK,
    { bytes = 28, pointer = function(gpr) return gpr.a0 end },
    function(_, view)
        local limit = random() % 3 == 0 and 26 or 14
        repeat
            for i = 0, 5 do
                view[i] = randomSigned(limit)
            end
        until hasLength(view)
        -- Some views look straight down, and some have no length.
        if random() % 8 == 0 then
            view[3], view[5] = view[0], view[2]
        end
        if random() % 32 == 0 then
            view[4] = view[1]
        end
        view[6] = random() % 2 == 0 and randomSigned(22) or 0
    end,
    {
        begin = function(_, view)
            if mainLoop and not toOverlay then
                writeVram('end')
                finish()
            end
            call = 'view ' .. words(view, 7)
        end,
        finish = function(gpr)
            out:write(string.format('%s %s %s %s\n', call, bit.tohex(gpr.v0), bytes(at.ls, 32), bytes(at.ws, 32)))
        end,
    })
repeatCalls(at.GsSetFlatLight, at.GsSetFlatLight + LIGHT_END, LIGHT_STACK,
    { bytes = 16, pointer = function(gpr) return gpr.a1 end },
    function(gpr, light)
        gpr.a0 = random() % 4 -- 3 is not a light
        local limit = random() % 3 == 0 and 14 or 10
        for i = 0, 2 do
            light[i] = randomSigned(limit)
        end
        if random() % 32 == 0 then
            light[0], light[1], light[2] = 0, 0, 0
        end
        light[3] = random() % 0x1000000
    end,
    {
        begin = function(gpr, light)
            call = string.format('light %x %s', tonumber(gpr.a0), words(light, 4))
        end,
        finish = function(gpr)
            out:write(string.format('%s %s %s %s\n', call, bit.tohex(gpr.v0), bytes(at.direction, 32),
                bytes(at.color, 32)))
        end,
    })

local started = false
onAddress(at.ResetGraph, function()
    if not started then
        started = true
        writeVram('start')
    end
end)
onAddress(at.control, function(gpr)
    out:write('control ' .. bit.tohex(gpr.a0) .. '\n')
end)
onAddress(at.list, function(gpr)
    local address, text = tonumber(gpr.a0), { 'list' }
    for _ = 1, 100000 do
        local tag = place(address, 'uint32_t*')[0]
        local count = bit.rshift(tag, 24)
        if count > 0 then
            text[#text + 1] = words(address + 4, count)
        end
        address = bit.band(tag, LIST_END)
        if address == LIST_END then
            out:write(table.concat(text, ' ') .. '\n')
            return
        end
    end
    error('a list of GPU packets does not end')
end)
onAddress(at.LoadImage, function(gpr)
    local rect = place(gpr.a0, 'int16_t*')
    out:write(string.format('load %x %x %x %x %s\n', rect[0], rect[1], rect[2], rect[3],
        words(gpr.a1, math.floor((rect[2] * rect[3] + 1) / 2))))
end)
onAddress(at.DsInit, function()
    for _, object in ipairs(STATE) do
        out:write(string.format('state %s %s\n', object[1], bytes(at[object[1]], object[2])))
    end
    local text = { 'gte' }
    for i = 0, 31 do
        text[#text + 1] = bit.tohex(PCSX.getRegisters().CP2C.r[i])
    end
    out:write(table.concat(text, ' ') .. '\n')
    mainLoop = true
end)

if toMovie then
    -- Movie_Start is in an overlay, so this also shows that the overlay is loaded.
    onAddress(at.Movie_Start, function()
        writeVram('end')
        out:write('movie\n')
        finish()
    end)
elseif toLoading then
    local inMovie = false
    onAddress(at.DecDCTin, function(gpr)
        inMovie = true
        local from = place(gpr.a0, 'uint32_t*')
        local count, hash = bit.band(from[0], 0xFFFF), 0
        for i = 0, count do
            hash = bit.bxor(bit.rol(hash, 5), from[i])
        end
        out:write(string.format('codes %x %s\n', count, bit.tohex(hash)))
    end)
    onAddress(at.Load_DrawNowLoading, function()
        if inMovie and not toTitle and not toPrologue and not toInputEnd then
            writeVram('end')
            out:write('loading\n')
            finish()
        end
    end)
    -- Another overlay can have code at the same address, so count only after the movie.
    local passes, last = 0, tonumber(os.getenv('DS_PASSES') or '300')
    local function countPass(name)
        passes = passes + 1
        if passes == last then
            writeVram('end')
            out:write(name .. ' ' .. bit.tohex(passes) .. '\n')
            finish()
        end
    end
    local pad, start = PCSX.SIO0.slots[1].pads[1], PCSX.CONSTS.PAD.BUTTON.START
    local prologuePasses = 0
    onAddress(at.Prologue_Run, function()
        if inMovie and toPrologue then
            countPass('prologue')
        elseif inMovie and toTitle then
            prologuePasses = prologuePasses + 1
            if prologuePasses == 100 and os.getenv('DS_START') ~= 'no' then
                pad.setOverride(start)
            end
        end
    end)
    onAddress(at.Title_Run, function()
        if inMovie and toTitle then
            if passes == 0 and os.getenv('DS_START') ~= 'no' then
                pad.clearOverride(start)
            end
            countPass('title')
        end
    end)
    if toInputEnd then
        local input = dofile('tools/native/input_file.lua')(assert(os.getenv('DS_INPUT'), 'DS_INPUT must name a file'))
        onAddress(at.PadGetState, function(gpr)
            if tonumber(gpr.a0) == 0 and input.pass() then
                writeVram('end')
                out:write('input ' .. bit.tohex(input.passes) .. '\n')
                finish()
            end
        end)
    end
elseif toOverlay then
    onAddress(at.File_Load, function(gpr)
        if tonumber(gpr.a1) == at.overlay then
            writeVram('end')
            out:write('overlay ' .. bit.tohex(gpr.a1) .. '\n')
            finish()
        end
    end)
end

local frames = 0
PictureRecordListener = PCSX.Events.createEventListener('GPU::Vsync', function()
    frames = frames + 1
    if frames >= frameLimit then
        out:write('error the run did not come to its end\n')
        out:close()
        PCSX.quit(1)
    end
end)
