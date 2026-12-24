-- Record the RAM of the game in some passes of the main loop.
--
-- tools/native/state.py compares the record with a state file of the native program, object
-- by object. The record holds the RAM of the game, so keep it in build/ (CLAUDE.md, rule 1).
-- Run the script in PCSX-Redux with no window, and with the settings folder of
-- docs/native-plan.md, "The input":
--
--   DS_DISC=us DS_INPUT=native/tests/menus-us.txt DS_OUT=build/native/state-us.emu ^
--       pcsx-redux.exe -no-ui -interpreter -debugger -fastboot -run ^
--       -portable <settings folder> -iso <cue> -dofile tools/native/state_record.lua
--
-- The buttons come from the file DS_INPUT (tools/native/input_file.lua), and the run ends at
-- its "end" line. DS_PASSES is FIRST-LAST/STEP, as in the option --state-passes of the
-- native program. The default is 1-999999/50. DS_FRAMES (20000) is the limit of the run.
--
-- A pass starts when the main loop calls PadGetState for port 0. The native program writes
-- its objects at the same place. native/platform/state_file.h tells the form of the file.
local ffi = require('ffi')
local bit = require('bit')

local PAD_GET_STATE = { us = 0x8004E48C, jp = 0x8004CB04 }
local PAGE, RAM_PAGES, SCRATCHPAD = 0x1000, 0x200, 0x400

local disc = os.getenv('DS_DISC') or 'us'
local address = assert(PAD_GET_STATE[disc], 'DS_DISC must be us or jp')
local first, last, step = (os.getenv('DS_PASSES') or '1-999999/50'):match('^(%d+)-(%d+)/(%d+)$')
first, last, step = tonumber(first), tonumber(last), tonumber(step)
assert(first and first > 0 and last >= first and step > 0, 'DS_PASSES must be FIRST-LAST/STEP')
local frameLimit = tonumber(os.getenv('DS_FRAMES') or '20000')
local input = dofile('tools/native/input_file.lua')(assert(os.getenv('DS_INPUT'), 'DS_INPUT must name a file'))
local out = assert(io.open(assert(os.getenv('DS_OUT'), 'DS_OUT must name a file'), 'wb'))

local ram = ffi.cast('uint8_t*', PCSX.getMemPtr())
local scratchpad = ffi.cast('uint8_t*', PCSX.getScratchPtr())
local before = ffi.new('uint8_t[?]', PAGE * (RAM_PAGES + 1))
local small = ffi.new('uint8_t[?]', PAGE) -- the scratchpad, and zeros after it

local function number(value)
    return string.char(bit.band(value, 0xFF), bit.band(bit.rshift(value, 8), 0xFF),
        bit.band(bit.rshift(value, 16), 0xFF), bit.band(bit.rshift(value, 24), 0xFF))
end

local function isSame(a, b)
    a, b = ffi.cast('uint32_t*', a), ffi.cast('uint32_t*', b)
    for i = 0, PAGE / 4 - 1 do
        if a[i] ~= b[i] then
            return false
        end
    end
    return true
end

local function writePass(pass)
    local pages = {}
    ffi.copy(small, scratchpad, SCRATCHPAD)
    for i = 0, RAM_PAGES do
        local from = i == RAM_PAGES and small or ram + i * PAGE
        if not isSame(from, before + i * PAGE) then
            ffi.copy(before + i * PAGE, from, PAGE)
            pages[#pages + 1] = number(i == RAM_PAGES and 0x1F800000 or bit.bor(0x80000000, i * PAGE))
            pages[#pages + 1] = ffi.string(from, PAGE)
        end
    end
    -- state.py finds the overlay from the RAM.
    out:write('PASS', number(pass), '\0\0\0\0', number(#pages / 2), table.concat(pages))
end

local function stop(code, message)
    if message then
        print('state_record: ' .. message)
    end
    out:close()
    PCSX.quit(code)
end

out:write('DSSTATE1', disc, '\0\0', 'emu\0')
-- A breakpoint and a listener end when Lua frees them, so they stay in globals.
StateRecordBreakpoint = PCSX.addBreakpoint(address, 'Exec', 4, 'state', function()
    if tonumber(PCSX.getRegisters().GPR.n.a0) ~= 0 then
        return true
    end
    local ok, message = pcall(function()
        local ended = input.pass()
        local pass = input.passes
        if pass >= first and pass <= last and (pass - first) % step == 0 then
            writePass(pass)
        end
        if ended then
            out:write('ENDS')
            stop(0)
        end
    end)
    if not ok then
        stop(1, tostring(message))
    end
    return true
end)

local frames = 0
StateRecordListener = PCSX.Events.createEventListener('GPU::Vsync', function()
    frames = frames + 1
    if frames >= frameLimit then
        stop(1, 'the run did not come to its end in ' .. frames .. ' frames')
    end
end)
