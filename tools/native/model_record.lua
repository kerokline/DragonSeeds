-- Record what the GTE and the 3D functions of the library do.
--
-- The record is the expected result of `model-test record` (native/tests/model_test.c).
-- It has no data from the disc, except the shape of a pixel that the game sets: all
-- arguments and all models are invented. Run the script in PCSX-Redux with no window:
--
--   DS_DISC=us DS_OUT=build/native/model-us.txt pcsx-redux.exe -no-ui ^
--       -interpreter -debugger -fastboot -run -iso <cue> -dofile tools/native/model_record.lua
--
-- At the first call of GsSortSprite, the script makes the game do other calls. Then the run
-- ends. For a command of the GTE, the script writes a small program to free memory: it loads
-- the registers, does the command, and stores the registers. The lines of the record have
-- numbers in hexadecimal. DATA is the data registers 0 to 27 of the GTE, with 0 for 15 and
-- 23. CONTROL is the control registers 0 to 30.
--
--   state ASPECT                 the matrix of the shape of a pixel
--   gte COMMAND DATA CONTROL DATA FLAG    one command: the registers before and after it
--   direction MATRIX             the directions of the lights, for the next calls
--   call NAME A0 A1 A2 CONTROL MEMORY RESULT MEMORY CONTROL   one call of a function, with
--                                the 24 words of memory at 0x80140000 before and after it
--   tree NAME FRAME COUNT SYSTEMS VIEW MATRIX MATRIX SYSTEMS   one call with a tree of
--                                coordinate systems. The last system is the argument. Each
--                                one has the words FLG, PARENT (0 is none), COORD and WORKM,
--                                and only FLG and WORKM after the call
--   camera FRAME COUNT SYSTEMS POINTS VIEW SYSTEMS   GsSetRefView2 with a system
--   model SIZE WORDS WORDS       a TMD at 0x80141000 before and after GsMapModelingData and
--                                GsLinkObject4
--   draw ATTRIBUTE SHIFT MODE OFFSET CONTROL SIZE WORDS COUNT ENTRIES   GsSortObject4 with
--                                that model: the packets at 0x80150000, and the entries of
--                                the table that changed (number and word)

local ffi = require('ffi')
local bit = require('bit')

local DISCS = {
    us = {
        GsSortSprite = 0x80035610, SetFogNearFar = 0x80034240, ApplyMatrix = 0x800343E0, DpqColor = 0x80034744,
        Square0 = 0x800349D8, RotTrans = 0x80034B10, RotMatrixYXZ = 0x80034B40, RotMatrixZYX = 0x80034DD0,
        ratan2 = 0x80035060, GsInitCoordinate2 = 0x80036790, GsSetLsMatrix = 0x8003682C,
        GsSetLightMatrix = 0x80036858, GsMapModelingData = 0x80037280, GsSetRefView2 = 0x80037F40,
        GsGetLw = 0x800385E0, GsGetLs = 0x800388A0, GsGetLws = 0x80038B70, GsLinkObject4 = 0x80038E90,
        GsSortObject4 = 0x80039020, count = 0x800972F8, lightMode = 0x8009738C, direction = 0x80097398,
        view = 0x80097428, aspect = 0x80097448, work = 0x80097480,
    },
    jp = {
        GsSortSprite = 0x80033C08, SetFogNearFar = 0x80032838, ApplyMatrix = 0x800329D8, DpqColor = 0x80032D3C,
        Square0 = 0x80032FD0, RotTrans = 0x80033108, RotMatrixYXZ = 0x80033138, RotMatrixZYX = 0x800333C8,
        ratan2 = 0x80033658, GsInitCoordinate2 = 0x80034D88, GsSetLsMatrix = 0x80034E24,
        GsSetLightMatrix = 0x80034E50, GsMapModelingData = 0x80035878, GsSetRefView2 = 0x80036538,
        GsGetLw = 0x80036BD8, GsGetLs = 0x80036E98, GsGetLws = 0x80037168, GsLinkObject4 = 0x80037488,
        GsSortObject4 = 0x80037618, count = 0x8009B954, lightMode = 0x8009AF78, direction = 0x800920C0,
        view = 0x80095D30, aspect = 0x80097E30, work = 0x8008F574,
    },
}
local at = assert(DISCS[os.getenv('DS_DISC') or 'us'], 'DS_DISC must be us or jp')
local calls = tonumber(os.getenv('DS_CALLS') or '400')
local out = assert(io.open(assert(os.getenv('DS_OUT'), 'DS_OUT must name a file'), 'w'))
local memory = ffi.cast('uint8_t*', PCSX.getMemPtr())

-- Free memory.
local BUFFER, MODEL, SYSTEMS, STUBS = 0x80140000, 0x80141000, 0x80143000, 0x80148000
local PACKETS, TABLE = 0x80150000, 0x80160000
local TABLE_LENGTH, TABLE_START = 12, 0x5AFFFFFF
local SCRATCHPAD = 0x1F800000

local function place(address, kind)
    return ffi.cast(kind or 'uint32_t*', memory + bit.band(address, 0x1FFFFF))
end
local function hex(word)
    return bit.tohex(word):gsub('^0+(%x)', '%1')
end
local function words(address, count)
    local from, text = place(address), {}
    for i = 0, count - 1 do
        text[#text + 1] = (hex(from[i]))
    end
    return table.concat(text, ' ')
end

-- ---- Invented numbers ----

local seed = 0x1998
local function random(count)
    seed = seed * 16807 % 0x7FFFFFFF
    return math.floor(seed / 0x80) % count
end
local function chance(count)
    return random(count) == 0
end
local function signed(limit)
    return random(limit * 2 + 1) - limit
end
local function pair(low, high)
    return bit.bor(bit.band(low, 0xFFFF), bit.lshift(high, 16))
end
local EDGES = { 0, 1, -1, 0x7FFF, -0x8000, 0x1000, -0x1000 }
-- A number of 16 bits. WILD numbers go to the limits of the GTE.
local function short(limit, wild)
    if not wild then
        return signed(limit)
    end
    return chance(3) and EDGES[random(#EDGES) + 1] or random(0x10000) - 0x8000
end
local function long(limit, wild)
    if not wild then
        return signed(limit)
    end
    local kind = random(4)
    if kind == 0 then
        return chance(2) and 0x7FFFFFFF or bit.tobit(0x80000000)
    end
    return bit.arshift(pair(random(0x10000), random(0x10000)), kind == 1 and 0 or random(16))
end

local function control()
    return PCSX.getRegisters().CP2C.r
end
local function controlWords()
    local from, text = control(), {}
    for i = 0, 30 do
        text[#text + 1] = (hex(from[i]))
    end
    return table.concat(text, ' ')
end

-- Values for the control registers 0 to 30.
local function controlValues(wild)
    local value = {}
    for _, first in ipairs({ 0, 8, 16 }) do
        for i = 0, 3 do
            value[first + i] = pair(short(0x1000, wild), short(0x1000, wild))
        end
        value[first + 4] = short(0x1000, wild)
    end
    for i = 0, 2 do
        value[5 + i] = long(i == 2 and 3000 or 600, wild)
        value[13 + i] = long(0xFF0, wild)
        value[21 + i] = long(0xFF0, wild)
    end
    if not wild then
        value[7] = 1200 + random(3000)
    end
    value[24], value[25] = long(0x1400000, wild), long(0x1000000, wild)
    value[26] = wild and random(0x10000) or 300 + random(700)
    value[27], value[28] = short(0x2000, wild), long(0x2000000, wild)
    value[29], value[30] = wild and short(0, true) or 0x155, wild and short(0, true) or 0x100
    return value
end
local function setControl(wild)
    local value, to = controlValues(wild), control()
    for i = 0, 30 do
        to[i] = bit.tobit(value[i])
    end
end

-- ---- The commands of the GTE ----

local COMMANDS = {
    0x0180001, 0x0280030, 0x1400006, 0x158002D, 0x168002E, 0x108041B, 0x118043F, 0x0E80413, 0x0F80416,
    0x0780010, 0x0A00428, 0x0480012, 0x0486012,
}
local function isStored(register)
    return register ~= 15 and register ~= 23
end

-- The program: a0 is the place of the registers before the command, and a1 after it.
local function writeStub(address, command)
    local to, n = place(address), 0
    local function emit(word)
        to[n] = bit.tobit(word)
        n = n + 1
    end
    for i = 0, 27 do
        if isStored(i) then
            emit(0xC8800000 + i * 0x10000 + i * 4) -- lwc2
        end
    end
    for i = 0, 30 do
        emit(0x8C880000 + (28 + i) * 4) -- lw t0
        emit(0)
        emit(0x48C80000 + i * 0x800) -- ctc2 t0
    end
    emit(0)
    emit(0)
    emit(0x4A000000 + command)
    emit(0)
    emit(0)
    for i = 0, 27 do
        if isStored(i) then
            emit(0xE8A00000 + i * 0x10000 + i * 4) -- swc2
        end
    end
    emit(0x4848F800) -- cfc2 t0, 31
    emit(0)
    emit(0xACA80000 + 28 * 4) -- sw t0
    emit(0x03E00008) -- jr ra
    emit(0)
end

local function doCommand(number, call)
    local command, wild = COMMANDS[number], chance(2)
    local to, after = place(BUFFER), place(BUFFER + 0x200)
    for i = 0, 2 do
        to[i * 2] = pair(short(700, wild), short(700, wild))
        to[i * 2 + 1] = short(700, wild)
    end
    if number >= 6 and number <= 9 and not wild then
        for i = 0, 2 do -- normals
            to[i * 2], to[i * 2 + 1] = pair(signed(0xFFF), signed(0xFFF)), signed(0xFFF)
        end
    end
    to[6] = pair(random(0x10000), random(0x10000))
    to[7] = random(0x10000)
    to[8] = wild and short(0, true) or random(0x1001)
    for i = 9, 11 do
        to[i] = short(0xFFF, wild)
    end
    for i = 12, 14 do
        to[i] = pair(short(400, wild), short(300, wild))
    end
    for i = 16, 19 do
        to[i] = wild and random(0x10000) or random(5000)
    end
    for i = 20, 27 do
        to[i] = pair(random(0x10000), random(0x10000))
    end
    to[15], to[23] = 0, 0
    local value = controlValues(wild)
    for i = 0, 30 do
        to[28 + i] = bit.tobit(value[i])
    end
    after[15], after[23] = 0, 0
    local before = words(BUFFER, 59)
    call(STUBS + number * 0x400, BUFFER, BUFFER + 0x200)
    out:write(string.format('gte %x %s %s\n', command, before, words(BUFFER + 0x200, 29)))
end

-- ---- The functions with simple arguments ----

local function putMatrix(address, wild)
    local half, word = place(address, 'int16_t*'), place(address)
    for i = 0, 8 do
        half[i] = short(0x1000, wild)
    end
    half[9] = 0
    for i = 5, 7 do
        word[i] = long(3000, wild and chance(3))
    end
end
local SIMPLE = {
    { 'SetFogNearFar', function(wild)
        local near = long(8000, wild)
        return near, chance(8) and near + random(120) or long(20000, wild), chance(2) and -1 - random(900) or 1 + random(900)
    end },
    { 'ApplyMatrix', function(wild)
        putMatrix(BUFFER, wild)
        local half = place(BUFFER + 0x20, 'int16_t*')
        half[0], half[1], half[2] = short(4000, wild), short(4000, wild), short(4000, wild)
        return BUFFER, BUFFER + 0x20, BUFFER + 0x30
    end },
    { 'DpqColor', function()
        return BUFFER, random(0x1001), BUFFER + 4
    end },
    { 'Square0', function(wild)
        for i = 0, 2 do
            place(BUFFER)[i] = long(6000, wild)
        end
        return BUFFER, BUFFER + 0x10, 0
    end },
    { 'RotTrans', function(wild)
        local half = place(BUFFER, 'int16_t*')
        half[0], half[1], half[2] = short(4000, wild), short(4000, wild), short(4000, wild)
        return BUFFER, BUFFER + 0x10, BUFFER + 0x20
    end },
    { 'RotMatrixYXZ', function()
        return BUFFER, BUFFER + 0x10, 0
    end },
    { 'RotMatrixZYX', function()
        return BUFFER, BUFFER + 0x10, 0
    end },
    { 'ratan2', function(wild)
        if chance(20) then
            return 0, 0, 0
        end
        -- The largest numbers have no angle on the PS1 (a division by 0).
        local limit = wild and 0x7FFFFFF or 5000
        return chance(20) and 0 or random(limit * 2) - limit, chance(20) and 0 or random(limit * 2) - limit, 0
    end },
    { 'GsSetLsMatrix', function(wild)
        putMatrix(BUFFER, wild)
        return BUFFER, 0, 0
    end },
    { 'GsSetLightMatrix', function(wild)
        putMatrix(at.direction, wild)
        out:write('direction ' .. words(at.direction, 8) .. '\n')
        putMatrix(BUFFER, wild)
        return BUFFER, 0, 0
    end },
}
local function doSimple(simple, call)
    local wild = chance(3)
    for i = 0, 23 do
        place(BUFFER)[i] = pair(random(0x10000), random(0x10000))
    end
    setControl(wild)
    local a0, a1, a2 = simple[2](wild)
    local before = string.format('call %s %s %s %s %s %s', simple[1], (hex(a0)), (hex(a1)), (hex(a2)),
        controlWords(), words(BUFFER, 24))
    local result = call(at[simple[1]], a0, a1, a2)
    out:write(string.format('%s %s %s %s\n', before, (hex(result)), words(BUFFER, 24), controlWords()))
end

-- ---- The coordinate systems ----

local SYSTEM_SIZE = 0x50
local function system(number)
    return SYSTEMS + (number - 1) * SYSTEM_SIZE
end
local function doTree(call)
    local count, frame, text = 1 + random(6), 5 + random(1000), {}
    local wild = chance(6)
    place(at.count)[0] = frame
    for i = 1, count do
        local to, parent = place(system(i)), i > 1 and not chance(5) and 1 + random(i - 1) or 0
        local kind = random(4)
        to[0] = kind < 2 and 0 or kind == 2 and frame or frame - 1
        putMatrix(system(i) + 4, wild)
        putMatrix(system(i) + 0x24, wild)
        to[17], to[18], to[19] = 0, parent > 0 and system(parent) or 0, 0
        text[#text + 1] = string.format('%s %x %s', (hex(to[0])), parent, words(system(i) + 4, 16))
    end
    local function after()
        local list = {}
        for i = 1, count do
            list[#list + 1] = words(system(i), 1) .. ' ' .. words(system(i) + 0x24, 8)
        end
        return table.concat(list, ' ')
    end
    local start = string.format('%x %x %s', frame, count, table.concat(text, ' '))
    if chance(3) then
        local to = place(BUFFER)
        local far = chance(4) and 200000 or 4000
        for i = 0, 2 do -- the two places are near: the library has a limit for the distance
            to[i] = signed(far)
            to[i + 3] = to[i] + signed(6000)
        end
        to[6] = chance(2) and 0 or signed(360 * 0x1000)
        to[7] = system(count)
        call(at.GsSetRefView2, BUFFER)
        out:write(string.format('camera %s %s %s %s\n', start, words(BUFFER, 7), words(at.view, 8), after()))
        return
    end
    local name = ({ 'GsGetLw', 'GsGetLs', 'GsGetLws' })[random(3) + 1]
    putMatrix(at.view, wild)
    local view = words(at.view, 8)
    for i = 0, 15 do
        place(BUFFER)[i] = 0
    end
    call(at[name], system(count), BUFFER, BUFFER + 0x20)
    out:write(string.format('tree %s %s %s %s %s\n', name, start, view, words(BUFFER, 16), after()))
end

-- ---- The models ----

local POINTS, NORMALS = 24, 16
-- The code, the flags, and the size of the types of primitives.
local TYPES = {
    { 0x20, 0, 16 }, { 0x21, 1, 16 }, { 0x24, 0, 24 }, { 0x25, 1, 28 }, { 0x28, 0, 20 }, { 0x29, 1, 16 },
    { 0x2C, 0, 32 }, { 0x2D, 1, 32 }, { 0x30, 0, 20 }, { 0x31, 1, 24 }, { 0x34, 0, 28 }, { 0x35, 1, 36 },
    { 0x38, 0, 24 }, { 0x39, 1, 28 }, { 0x3C, 0, 36 }, { 0x3D, 1, 44 },
    { 0x20, 4, 24 }, { 0x28, 4, 32 }, { 0x30, 4, 28 }, { 0x38, 4, 36 },
}

-- Write one primitive. The numbers of the points and the normals are the last words.
local function putPrimitive(address, kind)
    local code, flags, size = kind[1], kind[2], kind[3]
    local byte, half = place(address, 'uint8_t*'), place(address, 'uint16_t*')
    for i = 0, size - 1 do
        byte[i] = random(256)
    end
    byte[2], byte[3] = flags, code
    local corners = bit.band(code, 8) ~= 0 and 4 or 3
    local smooth, noLight = bit.band(code, 0x10) ~= 0, bit.band(code, 1) ~= 0
    local texture = bit.band(code, 4) ~= 0
    local colors = noLight and (smooth and corners or 1) or texture and 0 or flags == 4 and corners or 1
    local first = 2 + (texture and corners * 2 or 0) + colors * 2
    if colors > 0 then
        byte[first * 2 - colors * 4 + 3] = code
    end
    local used = {}
    local function corner()
        local number
        repeat
            number = random(POINTS)
        until not used[number]
        used[number] = true
        return number
    end
    if noLight then
        for i = 0, corners - 1 do
            half[first + i] = corner()
        end
    elseif smooth then
        for i = 0, corners - 1 do
            half[first + i * 2], half[first + i * 2 + 1] = random(NORMALS), corner()
        end
    else
        half[first] = random(NORMALS)
        for i = 1, corners do
            half[first + i] = corner()
        end
    end
    return size
end

local function doModel(number, call)
    local words32, points = place(MODEL), place(MODEL + 0x100, 'int16_t*')
    local objects, chosen = 1 + random(2), random(2)
    chosen = chosen < objects and chosen or 0
    local wild = chance(5)
    for i = 0, (0x100 + (POINTS + NORMALS) * 8) / 4 - 1 do
        words32[i] = 0
    end
    for i = 0, POINTS * 4 - 1 do
        points[i] = i % 4 == 3 and 0 or wild and chance(3) and short(0, true) or signed(500)
    end
    for i = POINTS * 4, (POINTS + NORMALS) * 4 - 1 do
        points[i] = i % 4 == 3 and 0 or signed(0xFFF)
    end
    words32[1] = objects
    local size, count = 0x100 + (POINTS + NORMALS) * 8, 0
    local start = size
    for run = 1, 1 + random(3) do
        local kind = TYPES[run == 1 and number % #TYPES + 1 or random(#TYPES) + 1]
        for _ = 1, 1 + random(6) do
            size = size + putPrimitive(MODEL + size, kind)
            count = count + 1
        end
    end
    -- The places in a TMD start after the number of objects.
    for i = 0, objects - 1 do
        local object = words32 + 2 + i * 7
        object[0], object[1] = 0x100 - 8, POINTS
        object[2], object[3] = 0x100 - 8 + POINTS * 8, NORMALS
        object[4], object[5] = start - 8, i == chosen and count or 0
    end
    if objects == 2 then -- the object with no primitives has a place of its own
        words32[2 + (1 - chosen) * 7 + 4] = size - 8
        words32[size / 4] = 0x12345678
        size = size + 4
    end
    local before = words(MODEL, size / 4)
    call(at.GsMapModelingData, MODEL)
    local object = place(BUFFER)
    for i = objects - 1, 0, -1 do
        call(at.GsLinkObject4, MODEL + 8, BUFFER, objects == 2 and (i == 1 and 1 - chosen or chosen) or 0)
    end
    out:write(string.format('model %x %s %s\n', size / 4, before, words(MODEL, size / 4)))

    for _ = 1, 3 do
        local shift = 2 + random(5)
        local offset = not wild and chance(3) and random(20) or 0
        local mode = random(4)
        local attribute = (chance(3) and 0x40 or 0) + (chance(3) and 0x20 + random(4) * 8 or 0) +
                              (chance(3) and 0x40000000 or 0) + random(8)
        if chance(30) then
            attribute = attribute + 0x80000000
        end
        object[0] = attribute
        place(at.lightMode)[0] = mode
        place(at.work)[0] = PACKETS
        local header = place(TABLE - 0x20)
        header[0], header[1], header[2], header[3], header[4] = TABLE_LENGTH, TABLE, offset, 0, TABLE
        setControl(false)
        if wild then
            control()[7] = signed(2000)
        end
        local line = string.format('draw %s %x %x %x %s', (hex(attribute)), shift, mode, offset, controlWords())
        call(at.GsSortObject4, BUFFER, TABLE - 0x20, shift, SCRATCHPAD)
        local used = (tonumber(place(at.work)[0]) - PACKETS) / 4
        local entries, list = place(TABLE), {}
        for i = 0, 2 ^ TABLE_LENGTH - 1 do
            if entries[i] ~= TABLE_START then
                list[#list + 1] = string.format('%x %s', i, (hex(entries[i])))
                entries[i] = TABLE_START
            end
        end
        out:write(string.format('%s %x %s %x %s\n', line, used, words(PACKETS, used), #list, table.concat(list, ' ')))
    end
end

-- ---- The run ----

local function work()
    local function call(address, a0, a1, a2, a3)
        return coroutine.yield(address, { a0 or 0, a1 or 0, a2 or 0, a3 or 0 })
    end
    out:write('state ' .. words(at.aspect, 8) .. '\n')
    for i, command in ipairs(COMMANDS) do
        writeStub(STUBS + i * 0x400, command)
    end
    for i = 0, 2 ^ TABLE_LENGTH - 1 do
        place(TABLE)[i] = TABLE_START
    end
    for _ = 1, calls do
        for i = 1, #COMMANDS do
            doCommand(i, call)
        end
        for i = 1, #SIMPLE do
            doSimple(SIMPLE[i], call)
        end
        for _ = 1, 4 do
            doTree(call)
        end
    end
    for i = 1, calls * 2 do
        doModel(i, call)
    end
end

local stop = false
local function finish(code, message)
    if not stop then
        stop = true
        if message then
            out:write('error ' .. message .. '\n')
        end
        out:close()
        PCSX.quit(code)
    end
end

local routine = coroutine.create(work)
-- Go on with the work up to its next call. The return address and the stack are those of
-- the call of the game.
local function step(gpr, back, result)
    local ok, address, arguments = coroutine.resume(routine, result)
    if not ok then
        error(address)
    end
    if address == nil then
        finish(0)
        return
    end
    gpr.a0, gpr.a1, gpr.a2, gpr.a3 = arguments[1], arguments[2], arguments[3], arguments[4]
    gpr.ra = back
    PCSX.getRegisters().pc = address
end

ModelRecordBreakpoints = {}
local function onAddress(address, act)
    ModelRecordBreakpoints[#ModelRecordBreakpoints + 1] = PCSX.addBreakpoint(address, 'Exec', 4, 'model', function()
        if not stop then
            local ok, message = pcall(act, PCSX.getRegisters().GPR.n)
            if not ok then
                finish(1, tostring(message))
            end
        end
        return true
    end)
end

local started = false
onAddress(at.GsSortSprite, function(gpr)
    if started then
        return
    end
    started = true
    local back = tonumber(gpr.ra)
    onAddress(back, function(after)
        step(after, back, tonumber(after.v0))
    end)
    step(gpr, back)
end)

local frames = 0
ModelRecordListener = PCSX.Events.createEventListener('GPU::Vsync', function()
    frames = frames + 1
    if frames >= 7200 then
        finish(1, 'the run did not come to its end')
    end
end)
