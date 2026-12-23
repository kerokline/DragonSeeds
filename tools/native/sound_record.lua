-- Record the calls of six sound functions of LIBSND in a run of the game.
--
-- The record is the expected result of the check of the native functions
-- (native/tests/sound_test.c). It holds sound headers from the disc of the
-- player, so keep it in build/ (CLAUDE.md, rule 1). Run the script in PCSX-Redux
-- with no window:
--
--   DS_DISC=us DS_OUT=build/native/sound-us.txt pcsx-redux.exe -no-ui ^
--       -interpreter -debugger -fastboot -run -iso <cue> ^
--       -dofile tools/native/sound_record.lua -logfile build/native/sound-us.log
--
-- The script presses no button and changes no memory. DS_FRAMES is the length of
-- the run in frames. The default reaches the demo battle, in less than ten
-- minutes.
--
-- Each line of the record has the name of the function, its second argument (the
-- number of the VAB, or the first argument if there is only one) and the result.
-- A function with no result has 0. After that, a line can have more:
--
--   SsVabOpenHead  the size of the header, its bytes before the call, and its
--                  bytes after the call
--   SsSeqOpen      the first 8 bytes of the data

local ffi = require('ffi')
local bit = require('bit')

-- The start of each function (config/symbol_addrs.us.txt and .jp.txt), and its
-- `jr $ra`. The result is in $v0 there.
local DISCS = {
    us = {
        SsVabOpenHead = { 0x8002B180, 0x8002B1AC },
        SsVabTransBody = { 0x8002B940, 0x8002B9F8 },
        SsVabTransCompleted = { 0x8002BAF0, 0x8002BB10 },
        SsVabClose = { 0x8002AD80, 0x8002ADF8 },
        SsSeqOpen = { 0x80020FC0, 0x8002124C },
        SsSeqClose = { 0x8001FA5C, 0x8001FA78 },
    },
    jp = {
        SsVabOpenHead = { 0x80029AF8, 0x80029B20 },
        SsVabTransBody = { 0x8002A228, 0x8002A2D8 },
        SsVabTransCompleted = { 0x8002A3D8, 0x8002A3F8 },
        SsVabClose = { 0x800296F8, 0x80029770 },
        SsSeqOpen = { 0x8001EE78, 0x8001F104 },
        SsSeqClose = { 0x8001DC34, 0x8001DC50 },
    },
}
local NO_RESULT = { SsVabClose = true, SsSeqClose = true }

local functions = assert(DISCS[os.getenv('DS_DISC') or 'us'], 'DS_DISC must be us or jp')
local frameLimit = tonumber(os.getenv('DS_FRAMES') or '14000')
local out = assert(io.open(assert(os.getenv('DS_OUT'), 'DS_OUT must name a file'), 'w'))
local memory = ffi.cast('uint8_t*', PCSX.getMemPtr())

local function bytes(address, count)
    local place, text = memory + bit.band(address, 0x1FFFFF), {}
    for i = 0, count - 1 do
        text[#text + 1] = string.format('%02x', place[i])
    end
    return table.concat(text)
end

-- The size of the part of a header that the library uses.
local function headSize(address)
    local head = memory + bit.band(address, 0x1FFFFF)
    local programs = (head[0] == 0x70 and head[4] >= 5) and 128 or 64
    return 0x20 + programs * 0x10 + (head[0x12] + head[0x13] * 256) * 0x200 + 0x200
end

local function signed(value)
    return bit.arshift(bit.lshift(tonumber(value), 16), 16)
end

-- A breakpoint and a listener end when Lua frees them, so they stay in globals.
SoundRecordBreakpoints = {}
local function onAddress(address, work)
    SoundRecordBreakpoints[#SoundRecordBreakpoints + 1] = PCSX.addBreakpoint(address, 'Exec', 4, 'sound', function()
        work(PCSX.getRegisters().GPR.n)
        return true
    end)
end

local open = {}
for name, place in pairs(functions) do
    onAddress(place[1], function(gpr)
        local call = { address = tonumber(gpr.a0) }
        if name == 'SsVabOpenHead' then
            call.argument = signed(gpr.a1)
            call.size = headSize(call.address)
            call.before = bytes(call.address, call.size)
        elseif name == 'SsVabTransBody' then
            call.argument = signed(gpr.a1)
        elseif name == 'SsSeqOpen' then
            call.argument = signed(gpr.a1)
            call.before = bytes(call.address, 8)
        else
            call.argument = signed(gpr.a0)
        end
        open[name] = call
    end)
    onAddress(place[2], function(gpr)
        local call = open[name]
        if call == nil then
            return
        end
        open[name] = nil
        out:write(string.format('%s %d %d', name, call.argument, NO_RESULT[name] and 0 or signed(gpr.v0)))
        if call.size ~= nil then
            out:write(string.format(' %x %s %s', call.size, call.before, bytes(call.address, call.size)))
        elseif call.before ~= nil then
            out:write(' ' .. call.before)
        end
        out:write('\n')
    end)
end

local frames = 0
SoundRecordListener = PCSX.Events.createEventListener('GPU::Vsync', function()
    frames = frames + 1
    if frames >= frameLimit then
        out:close()
        PCSX.quit(0)
    end
end)
