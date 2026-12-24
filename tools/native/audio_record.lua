-- Record how the game plays an audio track of the CD: the prologue, from its first call of
-- Snd_PlayXa to the title.
--
-- The record is evidence for the CD part (docs/native-plan.md). It has numbers only, and no
-- sound. Run the script in PCSX-Redux with no window:
--
--   DS_DISC=us DS_OUT=build/native/audio-us.txt pcsx-redux.exe -no-ui ^
--       -interpreter -debugger -fastboot -run -iso <cue> -dofile tools/native/audio_record.lua
--
-- The script presses no button. It takes about two minutes. Each line has the number of the
-- vertical blank, the number of calls of Prologue_Run, a name, and numbers in hexadecimal:
--
--   play ARGUMENT              Snd_PlayXa
--   stop                       Snd_StopXa
--   mix LEFT-LEFT ...          DsMix: the 4 bytes of the volume
--   command COMMAND PARAMETER RETRIES   DsCommand
--   packet MODE POSITION COMMAND        DsPacket
--   search                     CdSearchFile
--   system STATUS LENGTH       the status of LIBDS and the length of its queue changed
--   answer STATUS BYTES        Snd_XaPositionCallback: the 8 bytes of the answer
--   title                      the first call of Title_Run after it: the end

local ffi = require('ffi')
local bit = require('bit')

local DISCS = {
    us = {
        play = 0x80018CC4, stop = 0x8001A938, mix = 0x800330D0, command = 0x80031460, packet = 0x800316A4,
        search = 0x8002E930, answer = 0x8001B2E8, prologue = 0x800A718C, title = 0x8009E3A4,
        status = 0x80054574, length = 0x80097188,
    },
    jp = {
        play = 0x80017E50, stop = 0x800181F8, mix = 0x80031708, command = 0x8002FBF8, packet = 0x8002FE10,
        search = 0x8002D218, answer = 0x800181BC, prologue = 0x800A52C8, title = 0x8009CA14,
        status = 0x8005294C, length = 0x8005B650,
    },
}
local at = assert(DISCS[os.getenv('DS_DISC') or 'us'], 'DS_DISC must be us or jp')
local out = assert(io.open(assert(os.getenv('DS_OUT'), 'DS_OUT must name a file'), 'w'))
local memory = ffi.cast('uint8_t*', PCSX.getMemPtr())
local frames, passes, started, done = 0, 0, false, false

local function bytes(address, count)
    local text = {}
    if tonumber(address) == 0 then
        return '-'
    end
    for i = 0, count - 1 do
        text[#text + 1] = string.format('%02x', memory[bit.band(address, 0x1FFFFF) + i])
    end
    return table.concat(text)
end
local function word(address)
    return ffi.cast('int32_t*', memory + bit.band(address, 0x1FFFFF))[0]
end
local function report(...)
    if started and not done then
        out:write(string.format('%d %d %s\n', frames, passes, table.concat({ ... }, ' ')))
    end
end

AudioRecordBreakpoints = {}
local function onAddress(address, work)
    AudioRecordBreakpoints[#AudioRecordBreakpoints + 1] = PCSX.addBreakpoint(address, 'Exec', 4, 'audio', function()
        work(PCSX.getRegisters().GPR.n)
        return true
    end)
end
onAddress(at.prologue, function() passes = passes + 1 end)
onAddress(at.play, function(gpr)
    started = true
    report('play', bit.tohex(gpr.a0))
end)
onAddress(at.stop, function() report('stop') end)
onAddress(at.mix, function(gpr) report('mix', bytes(gpr.a0, 4)) end)
onAddress(at.command, function(gpr)
    report('command', bit.tohex(gpr.a0, 2), bytes(gpr.a1, 4), bit.tohex(gpr.a3))
end)
onAddress(at.packet, function(gpr)
    report('packet', bit.tohex(gpr.a0, 2), bytes(gpr.a1, 3), bit.tohex(gpr.a2, 2))
end)
onAddress(at.search, function() report('search') end)
onAddress(at.answer, function(gpr) report('answer', bit.tohex(gpr.a0, 2), bytes(gpr.a1, 8)) end)
onAddress(at.title, function()
    if started and passes > 0 and not done then
        report('title')
        done = true
        out:close()
        PCSX.quit(0)
    end
end)

local last
AudioRecordListener = PCSX.Events.createEventListener('GPU::Vsync', function()
    frames = frames + 1
    local now = string.format('system %d %d', word(at.status), word(at.length))
    if now ~= last then
        last = now
        report(now)
    end
    if frames >= 12000 and not done then
        done = true
        out:write('error the run did not come to its end\n')
        out:close()
        PCSX.quit(1)
    end
end)
