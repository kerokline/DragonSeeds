-- Record the calls that the game makes to LIBCD and LIBDS, with their results.
--
-- The record is the expected result of the check of the native functions
-- (native/tests/files_test.c). It has positions, sizes and checksums, and the table
-- of contents of the disc. Keep it in build/. Run the script in PCSX-Redux with no
-- window:
--
--   DS_DISC=us DS_OUT=build/native/files-us.txt pcsx-redux.exe -no-ui ^
--       -interpreter -debugger -fastboot -run -iso <cue> ^
--       -dofile tools/native/files_record.lua -logfile build/native/files-us.log
--
-- The script presses no button. It ends after DS_FRAMES vertical blanks.
--
-- Each line is one call from the game. Calls between library functions are not in
-- the record. A line has the number of the vertical blank at the start and at the
-- end of the call, the name, and then numbers in hexadecimal:
--
--   DsControl COMMAND PARAMETER RESULT BYTES     BYTES: the 8 bytes of the answer
--   DsControlB, CdControl, CdControlB            the same. "-" is a null pointer.
--   DsSystemStatus RESULT
--   DsGetToc RESULT BYTES                        4 bytes for each entry
--   CdSync MODE RESULT
--   CdIntToPos NUMBER BYTES
--   CdPosToInt BYTES RESULT
--   CdSearchFile NAME RESULT BYTES               BYTES: the CdlFILE, 24 bytes. The
--                                                bytes after the name are not set.
--   CdRead SECTORS ADDRESS MODE RESULT
--   CdReadSync MODE RESULT [CHECKSUM]            CHECKSUM: FNV-1a of the sectors of
--                                                the last CdRead, if RESULT is 0
--   CdRead2 MODE RESULT
--   open NAME MODE RESULT

local ffi = require('ffi')
local bit = require('bit')

-- The functions, and the text of the library (config/symbol_addrs.us.txt, .jp.txt and
-- the split configs).
local DISCS = {
    us = {
        library = { 0x8001E2E0, 0x80051090 },
        CdSync = 0x8002CB84, CdControl = 0x8002CBEC, CdControlB = 0x8002CE5C, CdIntToPos = 0x8002D04C,
        CdPosToInt = 0x8002D150, CdSearchFile = 0x8002E930, CdRead = 0x8002F860, CdReadSync = 0x8002F960,
        CdRead2 = 0x8002FBA0, DsSystemStatus = 0x80031D08, DsControl = 0x80033368, DsControlB = 0x800333D0,
        DsGetToc = 0x80033440, open = 0x8004B5B0,
    },
    jp = {
        library = { 0x8001CAA0, 0x8004F598 },
        CdSync = 0x8002B46C, CdControl = 0x8002B4D4, CdControlB = 0x8002B744, CdIntToPos = 0x8002B934,
        CdPosToInt = 0x8002BA38, CdSearchFile = 0x8002D218, CdRead = 0x8002E138, CdReadSync = 0x8002E238,
        CdRead2 = 0x8002E338, DsSystemStatus = 0x80030444, DsControl = 0x800319A0, DsControlB = 0x80031A08,
        DsGetToc = 0x80031A78, open = 0x80049BA8,
    },
}
local at = assert(DISCS[os.getenv('DS_DISC') or 'us'], 'DS_DISC must be us or jp')
local frameLimit = tonumber(os.getenv('DS_FRAMES') or '3000')
local out = assert(io.open(assert(os.getenv('DS_OUT'), 'DS_OUT must name a file'), 'w'))
local memory = ffi.cast('uint8_t*', PCSX.getMemPtr())
local frames = 0

local function unsigned(value)
    return tonumber(value) % 0x100000000
end

local function place(address)
    return memory + bit.band(address, 0x1FFFFF)
end

local function bytes(address, count)
    if unsigned(address) == 0 then
        return '-'
    end
    local from, text = place(address), {}
    for i = 0, count - 1 do
        text[#text + 1] = string.format('%02x', from[i])
    end
    return table.concat(text)
end

local function checksum(address, count)
    local from, hash = place(address), ffi.new('uint32_t', 0x811C9DC5)
    for i = 0, count - 1 do
        -- 64 bits hold the product. The cast keeps the low 32.
        hash = ffi.cast('uint32_t', bit.bxor(tonumber(hash), from[i]) % 0x100000000 * 0x1000193ULL)
    end
    return bit.tohex(tonumber(hash))
end

-- For each function: the text of the arguments at the start, and the text of the
-- results at the end.
local function hex(value) return string.format('%x', unsigned(value)) end
local function signed(gpr) return tostring(tonumber(ffi.cast('int32_t', gpr.v0))) end
local function name(address) return ffi.string(place(address)) end
local last
local function control(gpr)
    local answer = gpr.a2
    return hex(gpr.a0) .. ' ' .. bytes(gpr.a1, 4),
        function(done) return signed(done) .. ' ' .. bytes(answer, 8) end
end
local CALLS = {
    DsControl = control, DsControlB = control, CdControl = control, CdControlB = control,
    DsSystemStatus = function() return '', signed end,
    DsGetToc = function(gpr)
        local toc = gpr.a0
        return '', function(done) return signed(done) .. ' ' .. bytes(toc, 4 * (tonumber(done.v0) + 1)) end
    end,
    CdSync = function(gpr) return hex(gpr.a0), signed end,
    CdIntToPos = function(gpr)
        local position = gpr.a1
        return hex(gpr.a0), function() return bytes(position, 4) end
    end,
    CdPosToInt = function(gpr) return bytes(gpr.a0, 4), signed end,
    CdSearchFile = function(gpr)
        local file = gpr.a0
        return name(gpr.a1), function(done) return signed(done) .. ' ' .. bytes(file, 24) end
    end,
    CdRead = function(gpr)
        last = { unsigned(gpr.a1), unsigned(gpr.a0) * 0x800 }
        return hex(gpr.a0) .. ' ' .. hex(gpr.a1) .. ' ' .. hex(gpr.a2), signed
    end,
    CdReadSync = function(gpr)
        return hex(gpr.a0), function(done)
            local text = signed(done)
            if done.v0 == 0 and last then
                text = text .. ' ' .. checksum(last[1], last[2])
                last = nil
            end
            return text
        end
    end,
    CdRead2 = function(gpr) return hex(gpr.a0), signed end,
    open = function(gpr) return name(gpr.a0) .. ' ' .. hex(gpr.a1), signed end,
}

local function stop(code)
    out:close()
    PCSX.quit(code)
end

-- A breakpoint and a listener end when Lua frees them, so they stay in globals.
FilesRecordBreakpoints = {}
local function onAddress(address, work)
    FilesRecordBreakpoints[address] = PCSX.addBreakpoint(address, 'Exec', 4, 'files', function()
        local ok, message = pcall(work, PCSX.getRegisters().GPR.n)
        if not ok then
            out:write('error ' .. tostring(message) .. '\n')
            stop(1)
        end
        return true
    end)
end

-- One open call for each place in the game that a library function returns to.
local open = {}
for call, start in pairs(CALLS) do
    onAddress(at[call], function(gpr)
        local back = unsigned(gpr.ra)
        if back >= at.library[1] and back < at.library[2] then
            return
        end
        local text, finish = start(gpr)
        open[back] = { frames, call .. ' ' .. text, finish }
        if not FilesRecordBreakpoints[back] then
            onAddress(back, function(done)
                local entry = open[back]
                if entry then
                    open[back] = nil
                    out:write(string.format('%d %d %s %s\n', entry[1], frames, entry[2], entry[3](done)))
                    out:flush()
                end
            end)
        end
    end)
end

FilesRecordListener = PCSX.Events.createEventListener('GPU::Vsync', function()
    frames = frames + 1
    if frames >= frameLimit then
        stop(0)
    end
end)
