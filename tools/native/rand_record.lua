-- Record what the library function `rand` returns in a run of the game.
--
-- The record is the expected result of the check of the native `rand`
-- (native/tests/base_test.c). It comes from the disc of the player, so keep it
-- in build/ (CLAUDE.md, rule 1). Run the script in PCSX-Redux with no window:
--
--   DS_DISC=us DS_OUT=build/native/rand-us.txt pcsx-redux.exe -no-ui ^
--       -interpreter -debugger -fastboot -run -iso <cue> ^
--       -dofile tools/native/rand_record.lua -logfile build/native/rand-us.log
--
-- The script presses no button and changes no memory. Only battle code calls
-- `rand`. So the script waits for the demo battle, which starts when nobody
-- presses a button at the title.
--
-- Each line of the record has four numbers in hexadecimal:
--
--   the state before the call, the result, the state after the call, and the
--   return address of the call
--
-- The first lines, with "#", tell the disc and the state at the start. The result
-- is the value that the game gets: the script reads it where the call returns.
-- The script finds each caller in its first call. For the first calls of a
-- caller the result is "-", and the record has the two states only.
-- The run takes about ten minutes.

local ffi = require('ffi')
local bit = require('bit')

-- The function `rand` and its state (config/symbol_addrs.us.txt and .jp.txt).
local DISCS = {
    us = { rand = 0x80049D70, state = 0x8009D1F8 },
    jp = { rand = 0x80048368, state = 0x8005FC88 },
}
local disc = os.getenv('DS_DISC') or 'us'
local place = assert(DISCS[disc], 'DS_DISC must be us or jp')
local callLimit = tonumber(os.getenv('DS_CALLS') or '4000')
local frameLimit = tonumber(os.getenv('DS_FRAMES') or '40000')
local out = assert(io.open(assert(os.getenv('DS_OUT'), 'DS_OUT must name a file'), 'w'))

local memory = PCSX.getMemPtr()
local function state()
    return tonumber(ffi.cast('uint32_t*', memory + bit.band(place.state, 0x1FFFFF))[0])
end

local frames, calls = 0, 0
local breakpoints = {}  -- a breakpoint ends when Lua frees it, so keep each one
local hooked, waiting = {}, {}
local open_call = nil

local function onAddress(address, work)
    breakpoints[#breakpoints + 1] = PCSX.addBreakpoint(address, 'Exec', 4, 'rand', function()
        work(PCSX.getRegisters().GPR.n)
        return true
    end)
end

local function finish(code)
    out:close()
    PCSX.quit(code)
end

local function writeCall(result)
    out:write(string.format('%08x %s %08x %08x\n', open_call.before, result, state(), open_call.caller))
    open_call = nil
    calls = calls + 1
end

local firstCall = true
onAddress(place.rand, function(gpr)
    local caller = tonumber(gpr.ra)
    if firstCall then
        firstCall = false
        out:write(string.format('# first call: frame %d, state %08x\n', frames, state()))
    end
    if open_call ~= nil then
        writeCall('-')
    end
    if not hooked[caller] then
        waiting[caller] = true
    end
    open_call = { caller = caller, before = state() }
end)

-- Add the breakpoint of a new caller between two frames, not in a breakpoint.
local function hookCallers()
    for caller in pairs(waiting) do
        hooked[caller] = true
        onAddress(caller, function(gpr)
            if open_call ~= nil and open_call.caller == caller then
                writeCall(string.format('%04x', tonumber(gpr.v0)))
            end
        end)
    end
    waiting = {}
end

out:write('# disc ' .. disc .. '\n')
-- The listener must stay in a global: the event ends when Lua frees it.
RandRecordListener = PCSX.Events.createEventListener('GPU::Vsync', function()
    frames = frames + 1
    hookCallers()
    if frames % 500 == 0 then
        out:flush()
    end
    if calls >= callLimit then
        finish(0)
    elseif frames >= frameLimit then
        out:write(string.format('# stopped at the frame limit, %d\n', frames))
        finish(1)
    end
end)
