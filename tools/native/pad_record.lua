-- Record what LIBPAD and LIBMCRD do in each vertical blank, with the buttons of an input file.
--
-- The record is the expected result of the check of the native functions
-- (native/tests/input_test.c). It holds no game data, but keep it in build/. Run the
-- script from the folder of the repo, in PCSX-Redux with no window:
--
--   DS_DISC=us DS_INPUT=native/tests/menus-us.txt DS_OUT=build/native/pad-us.txt pcsx-redux.exe ^
--       -no-ui -interpreter -debugger -fastboot -run -portable <settings folder> -iso <cue> ^
--       -dofile tools/native/pad_record.lua -logfile build/native/pad-us.log
--
-- The settings folder has a pcsx.json with a controller in port 1 (digital or analog), no
-- controller in port 2 and no memory cards. With DS_MOTORS=yes, the script also writes
-- invented numbers in the place where the game keeps the strength of the motors.
--
-- Each line has a name and numbers. The numbers of a port are in hexadecimal:
--
--   start                    the call of PadStartCom
--   get PORT RESULT          PadGetState
--   act PORT LENGTH          PadSetAct. The bytes are in the read line.
--   align PORT BYTES RESULT  PadSetActAlign
--   exist CHANNEL RESULT     MemCardExist
--   accept CHANNEL RESULT    MemCardAccept
--   sync MODE RESULT COMMAND ERROR   MemCardSync
--   read BUTTONS ACT CARD PORT0 PORT1  one vertical blank, after LIBPAD read the ports.
--                            BUTTONS: the names from the input file. ACT: the 2 bytes for
--                            the motors of port 0. CARD: the command of LIBMCRD, its result,
--                            and 1 after its end. LIBMCRD works after LIBPAD, so a change
--                            comes in the next line. Each port has the buffer of the game (8
--                            bytes) and the fields in FIELDS, with "," between them.

local ffi = require('ffi')
local bit = require('bit')
local DISCS = {
    us = {
        PadStartCom = 0x8004E400, PadGetState = 0x8004E48C, PadSetAct = 0x8004E840, PadSetActAlign = 0x8004E7C0,
        MemCardExist = 0x8004B86C, MemCardAccept = 0x8004BAA8, MemCardSync = 0x8004C9AC,
        handlerEnd = 0x8004EBA0, ports = 0x8009D468, card = 0x8009D240, motors = 0x8008AA58,
    },
    jp = {
        PadStartCom = 0x8004CA78, PadGetState = 0x8004CB04, PadSetAct = 0x8004CEB8, PadSetActAlign = 0x8004CE38,
        MemCardExist = 0x80049E64, MemCardAccept = 0x8004A0A0, MemCardSync = 0x8004B01C,
        handlerEnd = 0x8004D218, ports = 0x8005FEF8, card = 0x8005FCD0, motors = 0x80095978,
    },
}
-- The fields of the state of a port in the library, and their sizes: the state, the step, the
-- type, the ID with functions, the command, the last command, the failures in a row, all
-- failures, the slots that have power, the actuator of each slot, the number of modes, the
-- mode now, the numbers of actuators and combinations.
local FIELDS = { { 0x49, 1 }, { 0x46, 1 }, { 0xE8, 1 }, { 0xE6, 2 }, { 0x36, 1 }, { 0x37, 1 }, { 0x4A, 1 },
    { 0x4C, 4 }, { 0x57, 6 }, { 0x5D, 6 }, { 0xE3, 1 }, { 0xE4, 1 }, { 0xE9, 1 }, { 0xEA, 1 } }
local PORT_SIZE = 0xF0

local at = assert(DISCS[os.getenv('DS_DISC') or 'us'], 'DS_DISC must be us or jp')
local input = dofile('tools/native/input_file.lua')(assert(os.getenv('DS_INPUT'), 'DS_INPUT must name a file'))
local out = assert(io.open(assert(os.getenv('DS_OUT'), 'DS_OUT must name a file'), 'w'))
local motors = os.getenv('DS_MOTORS') == 'yes'
local frameLimit = tonumber(os.getenv('DS_FRAMES') or '12000')
local memory = ffi.cast('uint8_t*', PCSX.getMemPtr())

local function bytes(address, count)
    local text = {}
    for i = 0, count - 1 do
        text[#text + 1] = string.format('%02x', memory[bit.band(address, 0x1FFFFF) + i])
    end
    return table.concat(text)
end
local function word(address)
    return ffi.cast('uint32_t*', memory + bit.band(address, 0x1FFFFF))[0]
end
local function finish(code)
    out:close()
    PCSX.quit(code)
end

-- A breakpoint and a listener end when Lua frees them, so they stay in globals.
PadRecordBreakpoints = {}
local function onAddress(address, work)
    PadRecordBreakpoints[#PadRecordBreakpoints + 1] = PCSX.addBreakpoint(address, 'Exec', 4, 'pad', function()
        local ok, message = pcall(work, PCSX.getRegisters().GPR.n)
        if not ok then
            out:write('error ' .. tostring(message) .. '\n')
            finish(1)
        end
        return true
    end)
end
-- Report the result of a function when it returns to the caller. work gives the text. Only
-- one call of each function is active at a time.
local returns = {}
local function onReturn(address, work)
    local text, pending
    onAddress(address, function(gpr)
        local from = tonumber(gpr.ra)
        text, pending = work(gpr), true
        if not returns[from] then
            returns[from] = {}
            onAddress(from, function(after)
                for _, report in ipairs(returns[from]) do
                    report(after)
                end
            end)
        end
        for _, report in ipairs(returns[from]) do
            if report == returns[address] then
                return
            end
        end
        returns[address] = returns[address] or function(after)
            if pending then
                pending = false
                out:write(text(after) .. '\n')
            end
        end
        table.insert(returns[from], returns[address])
    end)
end

local started, passes = false, 0
onAddress(at.PadStartCom, function()
    started = true
    out:write('start\n')
end)
local seed = 0x1998
onAddress(at.PadGetState, function(gpr)
    if tonumber(gpr.a0) == 0 then
        passes = passes + 1
        if input.pass() then
            finish(0)
        end
        if motors and passes % 7 == 0 then
            seed = seed * 16807 % 0x7FFFFFFF
            local place = bit.band(at.motors, 0x1FFFFF)
            memory[place + 1] = math.floor(seed / 0x80) % 0x100
            memory[place + 2] = math.floor(seed / 0x8000) % 0x100
        end
    end
end)
onReturn(at.PadGetState, function(gpr)
    local port = bit.tohex(gpr.a0, 2)
    return function(after) return 'get ' .. port .. ' ' .. bit.tohex(after.v0, 2) end
end)
onAddress(at.PadSetAct, function(gpr)
    out:write(string.format('act %s %d\n', bit.tohex(gpr.a0, 2), tonumber(gpr.a2)))
end)
onReturn(at.PadSetActAlign, function(gpr)
    local text = 'align ' .. bit.tohex(gpr.a0, 2) .. ' ' .. bytes(gpr.a1, 6)
    return function(after) return text .. ' ' .. bit.tohex(after.v0, 2) end
end)
onReturn(at.MemCardExist, function(gpr)
    local channel = bit.tohex(gpr.a0, 2)
    return function(after) return 'exist ' .. channel .. ' ' .. bit.tohex(after.v0, 2) end
end)
onReturn(at.MemCardAccept, function(gpr)
    local channel = bit.tohex(gpr.a0, 2)
    return function(after) return 'accept ' .. channel .. ' ' .. bit.tohex(after.v0, 2) end
end)
onReturn(at.MemCardSync, function(gpr)
    local mode, command, result = tonumber(gpr.a0), tonumber(gpr.a1), tonumber(gpr.a2)
    return function(after)
        return string.format('sync %d %s %s %s', mode, bit.tohex(after.v0), bit.tohex(word(command)),
            bit.tohex(word(result)))
    end
end)
onAddress(at.handlerEnd, function()
    if not started then
        return
    end
    local text = { 'read', input.held, bytes(at.motors + 1, 2),
        bytes(at.card, 1) .. ',' .. bytes(at.card + 4, 1) .. ',' .. bytes(at.card + 8, 1) }
    for port = 0, 1 do
        local base = at.ports + port * PORT_SIZE
        local fields = { bytes(word(base + 0x30), 8) }
        for _, field in ipairs(FIELDS) do
            fields[#fields + 1] = bytes(base + field[1], field[2])
        end
        text[#text + 1] = table.concat(fields, ',')
    end
    out:write(table.concat(text, ' ') .. '\n')
end)

local frames = 0
PadRecordListener = PCSX.Events.createEventListener('GPU::Vsync', function()
    frames = frames + 1
    if frames >= frameLimit then
        out:write('error the run did not come to its end\n')
        finish(1)
    end
end)
