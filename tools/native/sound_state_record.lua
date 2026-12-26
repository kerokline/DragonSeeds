-- Record gSndActive of the US disc, and what really plays, in a run of the game.
--
-- gSndActive (US 0x800884DC) has one bit for the CD stream and one for the music. This record
-- shows each write to it, and compares it with evidence that does not come from the game:
-- the state of the sequence in LIBSND, the notes that LIBSND starts, and the CD drive of the
-- emulator. The result is in docs/regions.md, "The pause".
--
-- Run the script in PCSX-Redux with no window, and with the settings folder of
-- docs/native-plan.md, "The input":
--
--   DS_INPUT=native/tests/menus-us.txt DS_OUT=build/native/active-us.txt pcsx-redux.exe -no-ui ^
--       -interpreter -debugger -fastboot -run -portable <settings folder> -iso <cue> ^
--       -dofile tools/native/sound_state_record.lua
--
-- The buttons come from the file DS_INPUT (tools/native/input_file.lua), and the run ends at its
-- "end" line. With no DS_INPUT, the script presses nothing. DS_FRAMES (14000) is the limit.
-- DS_PAUSE is a list of passes, for example 1200,1500. At each one the script makes the game
-- see no controller for 90 passes, and then presses START for "go on". The input file waits
-- for the end of the pause. The script does it with a write to D_8005AC50 (US 0x8005AC50),
-- the type of the controller that the main loop read immediately before.
--
-- The record has no data from the disc. Each line starts with the vertical blank and the pass
-- of the main loop:
--
--   write PC OLD NEW     the game writes gSndActive. The first lines, from before the main loop,
--       are the BIOS and the clear of the BSS: NEW is "?" if the write is not a `sw`
--   call NAME ARGUMENT RA   the game calls a function that starts or stops a sound
--   pause VALUE          gPadPaused changed
--   state ACTIVE SEQUENCE VOLUME NOTES DRIVE POSITION MODE DONE
--       each DS_STEP (15) vertical blanks: gSndActive, the flags of sequence 0 in LIBSND (1: plays,
--       2: pauses, 20: falls), its left volume, the notes that it started since the last line,
--       1 if the drive moved since the last line, its sector, its mode (bit 6: XA sound), and gXaDone
local ffi = require('ffi')
local bit = require('bit')

local ACTIVE, PAUSED, PAD_TYPE, XA_DONE = 0x800884DC, 0x8005ACA8, 0x8005AC50, 0x800937C0
local SCORES = 0x80093958           -- the pointers to the sequences (read by SsSeqCalledTbyT)
local PAD_GET_STATE, DISCONNECT_PAUSE, NOTE_ON = 0x8004E48C, 0x80013B54, 0x80022EE0
local CALLS = {
    Snd_LoadBgm = 0x800187F4, Snd_Unload = 0x80018BBC, Snd_PlayBgm = 0x8001A7B8, Snd_PauseBgm = 0x8001A7F0,
    Snd_FadeBgm = 0x8001A840, Snd_ResumeBgm = 0x8001A8E4, Snd_PlayXa = 0x80018CC4, Snd_StopXa = 0x8001A938,
    Snd_ResumeXa = 0x80019060,
}
local OUT_PASSES, WAIT_PASSES, START_PASSES = 90, 10, 3

local out = assert(io.open(assert(os.getenv('DS_OUT'), 'DS_OUT must name a file'), 'w'))
local frameLimit = tonumber(os.getenv('DS_FRAMES') or '14000')
local step = tonumber(os.getenv('DS_STEP') or '15')
local input = os.getenv('DS_INPUT') and dofile('tools/native/input_file.lua')(os.getenv('DS_INPUT'))
local pauses = {}
for pass in (os.getenv('DS_PAUSE') or ''):gmatch('%d+') do
    pauses[tonumber(pass)] = true
end

local memory = ffi.cast('uint8_t*', PCSX.getMemPtr())
local frames, passes, notes, pausePass, done = 0, 0, 0, nil, false

local function word(address)
    return ffi.cast('uint32_t*', memory + bit.band(address, 0x1FFFFF))[0]
end
local function report(...)
    if not done then
        out:write(string.format('%d %d %s\n', frames, passes, table.concat({ ... }, ' ')))
    end
end
local function stop(code)
    if not done then
        report(code == 0 and 'end' or 'limit')
        done = true
        out:close()
        PCSX.quit(code)
    end
end

-- The fields of one message of a protobuf: {number = value}. A value is a number or {start, size}.
local function fields(data, at, finish)
    local found = {}
    local function varint()
        local value, scale = 0, 1
        while true do
            local byte = data[at]
            at = at + 1
            value = value + bit.band(byte, 0x7F) * scale
            scale = scale * 128
            if byte < 128 then
                return value
            end
        end
    end
    while at < finish do
        local tag = varint()
        local kind, number = tag % 8, math.floor(tag / 8)
        if kind == 0 then
            found[number] = varint()
        elseif kind == 1 or kind == 5 then
            at = at + (kind == 1 and 8 or 4)
        elseif kind == 2 then
            local size = varint()
            found[number] = { at, size }
            at = at + size
        else
            error('a save state is not correct')
        end
    end
    return found
end

-- The sector and the mode of the drive, from a save state (src/core/sstate.h of PCSX-Redux).
local function drive()
    local state = PCSX.createSaveState()
    local data = ffi.cast('const uint8_t*', state.data)
    local cd = fields(data, 0, #state)[15]
    cd = fields(data, cd[1], cd[1] + cd[2])
    local at = fields(data, cd[35][1], cd[35][1] + cd[35][2])
    return ((at[1] or 0) * 60 + (at[2] or 0)) * 75 + (at[3] or 0) - 150, cd[29] or 0
end

-- A breakpoint and a listener end when Lua frees them, so they stay in globals.
SoundStateBreakpoints = {}
local function onAddress(address, kind, work)
    SoundStateBreakpoints[#SoundStateBreakpoints + 1] = PCSX.addBreakpoint(address, kind, 4, 'active', function()
        local ok, message = pcall(work, PCSX.getRegisters())
        if not ok then
            report('error', tostring(message))
            stop(1)
        end
        return true
    end)
end

onAddress(ACTIVE, 'Write', function(registers)
    -- The new value is in the register of the store. The breakpoint comes before the store.
    for _, pc in ipairs({ registers.pc, registers.pc - 4 }) do
        local code = word(pc)
        local base = registers.GPR.r[bit.band(bit.rshift(code, 21), 31)]
        if bit.rshift(code, 26) == 0x2B and bit.tobit(base + bit.arshift(bit.lshift(code, 16), 16)) == bit.tobit(ACTIVE) then
            report('write', bit.tohex(pc), word(ACTIVE), registers.GPR.r[bit.band(bit.rshift(code, 16), 31)])
            return
        end
    end
    report('write', bit.tohex(registers.pc), word(ACTIVE), '?')
end)
for name, address in pairs(CALLS) do
    onAddress(address, 'Exec', function(registers)
        report('call', name, bit.tohex(registers.GPR.n.a0), bit.tohex(registers.GPR.n.ra))
    end)
end
onAddress(NOTE_ON, 'Exec', function() notes = notes + 1 end)
onAddress(DISCONNECT_PAUSE, 'Exec', function()
    if pausePass and pausePass <= OUT_PASSES then
        ffi.cast('uint32_t*', memory + bit.band(PAD_TYPE, 0x1FFFFF))[0] = 0
    end
end)
onAddress(PAD_GET_STATE, 'Exec', function(registers)
    if tonumber(registers.GPR.n.a0) ~= 0 then
        return
    end
    if pausePass then
        local pad, start = PCSX.SIO0.slots[1].pads[1], PCSX.CONSTS.PAD.BUTTON.START
        pausePass = pausePass + 1
        if pausePass == OUT_PASSES + WAIT_PASSES then
            pad.setOverride(start)
        elseif pausePass == OUT_PASSES + WAIT_PASSES + START_PASSES then
            pad.clearOverride(start)
        elseif pausePass == OUT_PASSES + 2 * WAIT_PASSES then
            pausePass = nil
        end
        return
    end
    passes = passes + 1
    if input and input.pass() then
        stop(0)
    elseif pauses[passes] then
        pausePass = 0
    end
end)

local lastPaused, lastSector = 0, 0
SoundStateListener = PCSX.Events.createEventListener('GPU::Vsync', function()
    frames = frames + 1
    if done then
        return
    end
    local paused = word(PAUSED)
    if paused ~= lastPaused and passes > 0 then
        report('pause', paused)
        lastPaused = paused
    end
    if frames % step == 0 and passes > 0 then
        local ok, sector, mode = pcall(drive)
        if not ok then
            report('error', tostring(sector))
            return stop(1)
        end
        local score = word(SCORES)
        local flags, volume = 0, 0
        if score >= 0x80010000 and score < 0x80200000 then
            flags, volume = word(score + 152), bit.band(word(score + 88), 0xFFFF)
        end
        report('state', word(ACTIVE), bit.tohex(flags, 3), volume, notes, sector ~= lastSector and 1 or 0, sector,
            bit.tohex(mode, 2), word(XA_DONE))
        lastSector, notes = sector, 0
        collectgarbage()
    end
    if frames >= frameLimit then
        stop(input and 1 or 0)
    end
end)
