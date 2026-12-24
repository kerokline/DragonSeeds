-- Record what LIBSND writes to the sound chip in a run of the game.
--
-- The record is the expected result of the check of the native library
-- (native/tests/sound_replay.c). It holds sound headers and music from the disc of the
-- player, so keep it in build/ (CLAUDE.md, rule 1). Run the script in PCSX-Redux with no
-- window:
--
--   DS_DISC=us DS_OUT=build/native/spu-us.txt pcsx-redux.exe -no-ui ^
--       -interpreter -debugger -fastboot -run -iso <cue> -dofile tools/native/spu_record.lua
--
-- DS_FRAMES is the length of the run in frames. With DS_INPUT, the script presses the
-- buttons of that file (tools/native/input_file.lua), and the run ends at its "end" line.
--
-- The record starts at SsInit. The numbers are hexadecimal. The lines are:
--
--   call NAME A0 A1 A2 A3 [BYTES]   the game calls a function. SsVabOpenHead has the header,
--                                   and SsSeqOpen has the music.
--   end NAME V0                     the function returns
--   call SsSeqCalledTbyT ...        the library's own work at a vertical blank
--   envelope VALUE                  the library reads the envelope of the next voice
--   w REGISTER VALUE                a write to the register 0x1F801C00 + REGISTER
--   frame NUMBER                    a vertical blank of the emulator

local ffi = require('ffi')
local bit = require('bit')

-- The start of each function and each of its `jr $ra`. SpuGetVoiceEnvelope loads its result
-- immediately before the `jr $ra`, and the register changes one instruction later (the load
-- delay). So its place is the instruction after the one call of it, in _SsVmFlush.
local DISCS = {
    us = {
        SsInit = { 0x8001FFE0, 0x80020010 },
        SsSetTableSize = { 0x80024FF0, 0x80025200 },
        SsSetTickMode = { 0x80025210, 0x80025350 },
        SsStart2 = { 0x80023EA0, 0x80023EB8 },
        SsEnd = { 0x8001FE40, 0x8001FEE4 },
        SsQuit = { 0x800235D0, 0x800235E8 },
        SsVabOpenHead = { 0x8002B180, 0x8002B1AC },
        SsVabTransBody = { 0x8002B940, 0x8002B9F8 },
        SsVabTransCompleted = { 0x8002BAF0, 0x8002BB10 },
        SsVabClose = { 0x8002AD80, 0x8002ADF8 },
        SsSeqOpen = { 0x80020FC0, 0x8002124C },
        SsSeqClose = { 0x8001FA5C, 0x8001FA78 },
        SsSeqPlay = { 0x80023550, 0x80023580 },
        SsSeqPause = { 0x800234FC, 0x8002351C },
        SsSeqReplay = { 0x8002370C, 0x8002372C },
        SsSeqSetVol = { 0x80025480, 0x800254E0 },
        SsSeqSetCrescendo = { 0x8001FB50, 0x8001FBC4 },
        SsSeqSetDecrescendo = { 0x8001FD14, 0x8001FD8C },
        SsSetMVol = { 0x80023880, 0x800238C8 },
        SsSetSerialVol = { 0x80024EE0, 0x80024FDC },
        SsSetMono = { 0x8002AD60, 0x8002AD68 },
        SsSetStereo = { 0x8002AD70, 0x8002AD74 },
        SsVoKeyOn = { 0x800253A0, 0x800253E4 },
        SsVoKeyOff = { 0x80025360, 0x80025394 },
        SsUtAllKeyOff = { 0x80025840, 0x80025978 },
        SsUtSetReverbType = { 0x80026F50, 0x80026FE4 },
        SsUtSetReverbDepth = { 0x80026EC0, 0x80026F44 },
        SsUtReverbOn = { 0x80027130, 0x80027148 },
        SsSeqCalledTbyT = { 0x80023F60, 0x800241C8 },
        SpuGetVoiceEnvelope = { 0x80027CB0, 0x800273C8 },
    },
    jp = {
        SsInit = { 0x8001E158, 0x8001E180 },
        SsSetTableSize = { 0x80023418, 0x80023628 },
        SsSetTickMode = { 0x80023638, 0x80023778 },
        SsStart2 = { 0x80021E28, 0x80021E40 },
        SsEnd = { 0x8001DFB8, 0x8001E05C },
        SsQuit = { 0x80021558, 0x80021570 },
        SsVabOpenHead = { 0x80029AF8, 0x80029B20 },
        SsVabTransBody = { 0x8002A228, 0x8002A2D8 },
        SsVabTransCompleted = { 0x8002A3D8, 0x8002A3F8 },
        SsVabClose = { 0x800296F8, 0x80029770 },
        SsSeqOpen = { 0x8001EE78, 0x8001F104 },
        SsSeqClose = { 0x8001DC34, 0x8001DC50 },
        SsSeqPlay = { 0x800214D8, 0x80021508 },
        SsSeqPause = { 0x80021484, 0x800214A4 },
        SsSeqReplay = { 0x80021694, 0x800216B4 },
        SsSeqSetVol = { 0x800238A8, 0x80023908 },
        SsSeqSetCrescendo = { 0x8001DDB8, 0x8001DDE4 },
        SsSeqSetDecrescendo = { 0x8001DF4C, 0x8001DF78 },
        SsSetMVol = { 0x80021808, 0x80021850 },
        SsSetSerialVol = { 0x80023308, 0x80023404 },
        SsSetMono = { 0x800296D8, 0x800296E0 },
        SsSetStereo = { 0x800296E8, 0x800296EC },
        SsVoKeyOn = { 0x800237C8, 0x8002380C },
        SsVoKeyOff = { 0x80023788, 0x800237BC },
        SsUtAllKeyOff = { 0x80023CE8, 0x80023E20 },
        SsUtSetReverbType = { 0x80025798, 0x8002582C },
        SsUtSetReverbDepth = { 0x80025708, 0x8002578C },
        SsUtReverbOn = { 0x80025978, 0x80025990 },
        SsSeqCalledTbyT = { 0x80021EE8, 0x80022150 },
        SpuGetVoiceEnvelope = { 0x800264F8, 0x80025C10 },
    },
}
local functions = assert(DISCS[os.getenv('DS_DISC') or 'us'], 'DS_DISC must be us or jp')
local frameLimit = tonumber(os.getenv('DS_FRAMES') or '14000')
local PAD_GET_STATE = { us = 0x8004E48C, jp = 0x8004CB04 }
local out = assert(io.open(assert(os.getenv('DS_OUT'), 'DS_OUT must name a file'), 'w'))
local memory = ffi.cast('uint8_t*', PCSX.getMemPtr())
local started = false

local function place(address)
    return memory + bit.band(address, 0x1FFFFF)
end
local function hex(value)
    return bit.tohex(tonumber(value))
end
local function bytes(address, count)
    local from, text = place(address), {}
    for i = 0, count - 1 do
        text[#text + 1] = string.format('%02x', from[i])
    end
    return table.concat(text)
end

-- The size of the part of a VAB header that the library uses.
local function headSize(address)
    local head = place(address)
    local programs = (head[0] == 0x70 and head[4] >= 5) and 128 or 64
    return 0x20 + programs * 0x10 + (head[0x12] + head[0x13] * 256) * 0x200 + 0x200
end

-- The size of a sequence: to its end event, FF 2F 00.
local function musicSize(address)
    local from = place(address)
    for i = 0, 0x40000 do
        if from[i] == 0xFF and from[i + 1] == 0x2F and from[i + 2] == 0 then
            return i + 3
        end
    end
    error('the music has no end')
end

-- A breakpoint and a listener end when Lua frees them, so they stay in globals.
SpuRecordBreakpoints = {}
local function stopAt(address, kind, width, work)
    SpuRecordBreakpoints[#SpuRecordBreakpoints + 1] = PCSX.addBreakpoint(address, kind, width, 'spu', function(at)
        work(PCSX.getRegisters(), at)
        return true
    end)
end

for name, places in pairs(functions) do
    local isEnvelope = name == 'SpuGetVoiceEnvelope'
    if not isEnvelope then
        stopAt(places[1], 'Exec', 4, function(registers)
            local gpr = registers.GPR.n
            started = started or name == 'SsInit'
            if not started then
                return
            end
            out:write(string.format('call %s %s %s %s %s', name, hex(gpr.a0), hex(gpr.a1), hex(gpr.a2), hex(gpr.a3)))
            if name == 'SsVabOpenHead' then
                out:write(' ' .. bytes(gpr.a0, headSize(gpr.a0)))
            elseif name == 'SsSeqOpen' then
                out:write(' ' .. bytes(gpr.a0, musicSize(gpr.a0)))
            end
            out:write('\n')
        end)
    end
    for i = 2, #places do
        stopAt(places[i], 'Exec', 4, function(registers)
            if started then
                out:write(isEnvelope and 'envelope ' or 'end ' .. name .. ' ', hex(registers.GPR.n.v0), '\n')
            end
        end)
    end
end

stopAt(0x1F801C00, 'Write', 0x200, function(registers, at)
    if not started then
        return
    end
    local code = ffi.cast('uint32_t*', place(registers.pc))[0]
    assert(bit.rshift(code, 26) == 0x29, 'the write is not sh: ' .. hex(registers.pc) .. ' ' .. hex(code))
    local value = registers.GPR.r[bit.band(bit.rshift(code, 16), 31)]
    out:write(string.format('w %03x %04x\n', bit.band(at, 0x3FF), bit.band(value, 0xFFFF)))
end)

local frames = 0
local function finish()
    out:close()
    PCSX.quit(0)
end
if os.getenv('DS_INPUT') then
    local input = dofile('tools/native/input_file.lua')(os.getenv('DS_INPUT'))
    stopAt(PAD_GET_STATE[os.getenv('DS_DISC') or 'us'], 'Exec', 4, function(registers)
        if tonumber(registers.GPR.n.a0) == 0 and input.pass() then
            finish()
        end
    end)
end
SpuRecordListener = PCSX.Events.createEventListener('GPU::Vsync', function()
    frames = frames + 1
    if started then
        out:write('frame ', hex(frames), '\n')
    end
    if frames >= frameLimit then
        finish()
    end
end)
