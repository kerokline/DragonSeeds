-- Record what the memory card functions do: each call, its result, and each vertical blank.
--
-- The record is the expected result of the check of the native functions
-- (native/tests/card_test.c). It holds the data of each read and write, so keep it in build/.
-- Run the script from the folder of the repo, in PCSX-Redux with no window:
--
--   DS_DISC=us DS_CALLS=native/tests/card-calls-a.txt DS_OUT=build/native/card-us-a.txt pcsx-redux.exe ^
--       -no-ui -interpreter -debugger -fastboot -run -portable <settings folder> -iso <cue> ^
--       -dofile tools/native/card_record.lua -logfile build/native/card-us-a.log
--
-- The settings folder has a pcsx.json that tells which slots have a card, and the card files.
--
-- With DS_CALLS, the game stops after its start, and the script calls the functions of the
-- file. card-calls-a.txt tells the format. With DS_INPUT in its place, the game goes on with
-- the buttons of an input file, and the script records the calls of the game. DS_SAVE names
-- a file for the save block of the game at the end of that run. A new game needs a long time
-- to come to its save scene. DS_SCENE=FIRST,SECOND goes there: in the pass FIRST of the input
-- file the game loads the town (JOB/SM.X), and in the pass SECOND it starts the save scene,
-- with invented data in the save block. The first pass must be in the menu of the title.
--
-- Each line has a name and words. A number is in hexadecimal:
--
--   init, start, bu          MemCardInit, MemCardStart, _bu_init
--   exist CHANNEL            and accept, format
--   create CHANNEL NAME BLOCKS, delete CHANNEL NAME
--   read CHANNEL NAME OFFSET SIZE, write CHANNEL NAME OFFSET DATA
--   entries CHANNEL NAME START COUNT
--   sync MODE
--   data DATA                the buffer of the last read, when MemCardSync gives its end
--   = RESULT ...             the end of the call before. sync also has the command and its
--                            result. entries has the number of files, and each file: 28
--                            bytes (the name, the state, the size) and the first sector.
--   blank COMMAND RESULT END one vertical blank, and the state of LIBMCRD after it. It can
--                            come between a call and its end.

local ffi = require('ffi')
local bit = require('bit')
local DISCS = {
    us = {
        init = 0x8004B790, start = 0x8004B7DC, bu = 0x80049AC0, exist = 0x8004B86C, accept = 0x8004BAA8,
        read = 0x8004C2F8, write = 0x8004C518, entries = 0x8004C738, sync = 0x8004C9AC, create = 0x8004CAC8,
        delete = 0x8004CCD0, format = 0x8004CE8C, VSync = 0x8002BD50, PadStartCom = 0x8004E400,
        PadGetState = 0x8004E48C, blankEnd = 0x8002C6DC, card = 0x8009D240, save = 0x80084350, saveSize = 0x1000,
        mode = 0x8008A780, story = 0x8008A960, scene = 0x8008A778, session = 0x80086360, title = 0x8008A858,
    },
    jp = {
        init = 0x80049D88, start = 0x80049DD4, bu = 0x800480B8, exist = 0x80049E64, accept = 0x8004A0A0,
        read = 0x8004A970, write = 0x8004AB90, entries = 0x8004ADB0, sync = 0x8004B01C, create = 0x8004B138,
        delete = 0x8004B340, format = 0x8004B4FC, VSync = 0x8002A638, PadStartCom = 0x8004CA78,
        PadGetState = 0x8004CB04, blankEnd = 0x8002AFC4, card = 0x8005FCD0, save = 0x8008F600, saveSize = 0xD80,
        mode = 0x80099044, story = 0x8009BA34, scene = 0x8009903C, session = 0x80091FE0, title = 0x8009AEC8,
    },
}
-- Memory that the game does not use yet at its start: the code of the script, a name, the
-- results, the files and the data.
local CODE, NAME, RESULTS, ENTRIES, DATA = 0x80100000, 0x80100100, 0x80100200, 0x80100400, 0x80110000

local at = assert(DISCS[os.getenv('DS_DISC') or 'us'], 'DS_DISC must be us or jp')
local callsPath, inputPath = os.getenv('DS_CALLS'), os.getenv('DS_INPUT')
assert((callsPath == nil) ~= (inputPath == nil), 'give DS_CALLS or DS_INPUT')
local sceneFirst, sceneSecond = (os.getenv('DS_SCENE') or ''):match('^(%d+),(%d+)$')
local passes = 0
local input = inputPath and dofile('tools/native/input_file.lua')(inputPath)
local out = assert(io.open(assert(os.getenv('DS_OUT'), 'DS_OUT must name a file'), 'w'))
local frameLimit = tonumber(os.getenv('DS_FRAMES') or '20000')
local memory = ffi.cast('uint8_t*', PCSX.getMemPtr())

local function place(address)
    return memory + bit.band(address, 0x1FFFFF)
end
local function word(address)
    return ffi.cast('uint32_t*', place(address))[0]
end
local function setWord(address, value)
    ffi.cast('uint32_t*', place(address))[0] = value
end
local function bytes(address, count)
    local from, text = place(address), {}
    for i = 0, count - 1 do
        text[i + 1] = string.format('%02x', from[i])
    end
    return table.concat(text)
end
local function hex(value)
    return (bit.tohex(value):gsub('^0+(%x)', '%1'))
end
local function finish(code)
    if code == 0 and os.getenv('DS_SAVE') then
        local file = assert(io.open(os.getenv('DS_SAVE'), 'wb'))
        file:write(ffi.string(place(at.save), at.saveSize))
        file:close()
    end
    out:close()
    PCSX.quit(code)
end

-- A breakpoint and a listener end when Lua frees them, so they stay in globals.
CardRecordBreakpoints = {}
local function onAddress(address, work)
    CardRecordBreakpoints[#CardRecordBreakpoints + 1] = PCSX.addBreakpoint(address, 'Exec', 4, 'card', function()
        local ok, message = pcall(work, PCSX.getRegisters().GPR.n)
        if not ok then
            out:write('error ' .. tostring(message) .. '\n')
            finish(1)
        end
        return true
    end)
end

-- Each function has its words, and the text of its result. The library calls some of these
-- functions itself. The record has only the calls of the game or of the script.
local lastRead
local function channel(gpr) return hex(gpr.a0) end
local function named(gpr) return channel(gpr) .. ' ' .. ffi.string(place(gpr.a1)) end
local function stack(gpr, index) return word(tonumber(gpr.sp) + index * 4) end
local FUNCTIONS = {
    init = {}, start = {}, bu = {}, exist = { channel }, accept = { channel }, format = { channel },
    create = { function(gpr) return named(gpr) .. ' ' .. hex(gpr.a2) end },
    delete = { named },
    read = { function(gpr)
        lastRead = { tonumber(gpr.a2), stack(gpr, 4) }
        return named(gpr) .. ' ' .. hex(gpr.a3) .. ' ' .. hex(stack(gpr, 4))
    end },
    write = { function(gpr) return named(gpr) .. ' ' .. hex(gpr.a3) .. ' ' .. bytes(gpr.a2, stack(gpr, 4)) end },
    entries = {
        function(gpr) return named(gpr) .. ' ' .. hex(stack(gpr, 4)) .. ' ' .. hex(stack(gpr, 5)) end,
        function(gpr)
            local buffer, count = tonumber(gpr.a2), tonumber(gpr.a3)
            return function(after)
                -- After an error, the function does not write the count.
                if tonumber(after.v0) ~= 0 then
                    return ''
                end
                local text = { ' ', hex(word(count)) }
                for i = 0, word(count) - 1 do
                    text[#text + 1] = ' ' .. bytes(buffer + i * 0x28, 28) .. ' ' .. hex(word(buffer + i * 0x28 + 0x20))
                end
                return table.concat(text)
            end
        end,
    },
    sync = {
        channel,
        function(gpr)
            local command, result = tonumber(gpr.a1), tonumber(gpr.a2)
            return function(after)
                if tonumber(after.v0) == 0xFFFFFFFF then
                    return ''
                end
                local text = ' ' .. hex(word(command)) .. ' ' .. hex(word(result))
                if tonumber(after.v0) == 1 and word(command) == 3 and lastRead then
                    text = text .. '\ndata ' .. bytes(lastRead[1], lastRead[2])
                end
                return text
            end
        end,
    },
}
local active
local returns = {}
for name, functions in pairs(FUNCTIONS) do
    onAddress(at[name], function(gpr)
        if active then
            return
        end
        local from = tonumber(gpr.ra)
        active = { from = from, sp = tonumber(gpr.sp), result = functions[2] and functions[2](gpr) }
        out:write(name .. (functions[1] and ' ' .. functions[1](gpr) or '') .. '\n')
        if not returns[from] then
            returns[from] = true
            onAddress(from, function(after)
                if active and active.from == from and active.sp == tonumber(after.sp) then
                    out:write('= ' .. hex(after.v0) .. (active.result and active.result(after) or '') .. '\n')
                    active = nil
                end
            end)
        end
    end)
end
onAddress(at.blankEnd, function()
    out:write(string.format('blank %s %s %s\n', hex(word(at.card)), hex(word(at.card + 4)), hex(word(at.card + 8))))
end)

-- A state word has its number, and 1 in the high half at its start (docs/modes.md).
local function goToSaveScene()
    passes = passes + 1
    if passes == tonumber(sceneFirst) then
        setWord(at.mode, 0x10003)
        setWord(at.story, 0x10007)
    elseif passes == tonumber(sceneSecond) then
        -- The money, the date, and the counts of the weapons and the reflectors (docs/save.md). The
        -- places are from the US disc. On JP, some of them are other data of the save.
        for i = 0x200, at.saveSize - 2 do
            place(at.save)[i] = i >= 0x239 and i < 0x2EB and 1 + i % 97 or 0
        end
        setWord(at.save + 0x224, 12345)
        for i = 0x228, 0x230, 4 do
            setWord(at.save + i, 1)
        end
        setWord(at.session + 0x40, 1) -- the game has no file yet
        setWord(at.session + 0x44, 0x5A) -- the two sums of the name of the player
        setWord(at.session + 0x48, 0xA5)
        ffi.copy(place(at.title), '\130\115\130\100\130\114\130\115')
        setWord(at.scene, 0x10008)
    end
end

if input then
    onAddress(at.PadGetState, function(gpr)
        if tonumber(gpr.a0) == 0 then
            if sceneFirst then
                goToSaveScene()
            end
            if input.pass() then
                finish(0)
            end
        end
    end)
else
    local calls = {}
    for line in io.lines(callsPath) do
        local words = {}
        for text in line:gsub('#.*', ''):gmatch('%S+') do
            words[#words + 1] = text
        end
        if words[1] == 'blanks' then
            for _ = 1, tonumber(words[2]) do
                calls[#calls + 1] = { 'VSync' }
            end
        elseif words[1] then
            calls[#calls + 1] = words
        end
    end
    local nextCall = 0
    local function call(gpr)
        nextCall = nextCall + 1
        local words = calls[nextCall]
        if not words then
            return finish(0)
        end
        local name = words[1]
        local function number(index) return assert(tonumber(words[index], 16), 'a call is not correct: ' .. name) end
        gpr.t9 = assert(at[name], 'there is no function ' .. name)
        gpr.a0 = name == 'VSync' and 0 or number(2)
        if name == 'sync' then
            gpr.a1, gpr.a2 = RESULTS, RESULTS + 4
        elseif words[3] then
            ffi.copy(place(NAME), words[3])
            gpr.a1 = NAME
        end
        if name == 'create' then
            gpr.a2 = number(4)
        elseif name == 'read' or name == 'write' then
            gpr.a2, gpr.a3 = DATA, number(4)
            setWord(tonumber(gpr.sp) + 16, number(5))
            for i = 0, number(5) - 1 do
                place(DATA)[i] = name == 'read' and 0xEE or bit.band(i * 7 + bit.rshift(i, 7) * 13 + number(6), 0xFF)
            end
        elseif name == 'entries' then
            gpr.a2, gpr.a3 = ENTRIES, RESULTS + 8
            setWord(tonumber(gpr.sp) + 16, number(4))
            setWord(tonumber(gpr.sp) + 20, number(5))
        end
    end
    local hasCode = false
    onAddress(at.PadStartCom, function()
        if hasCode then
            return
        end
        hasCode = true
        -- addiu $sp, $sp, -0x40; loop: nop; jalr $t9; nop; j loop; nop
        for i, code in ipairs({ 0x27BDFFC0, 0, 0x0320F809, 0, 0x08000000 + bit.band(CODE + 4, 0xFFFFFFF) / 4, 0 }) do
            setWord(CODE + (i - 1) * 4, code)
        end
        PCSX.getRegisters().pc = CODE
    end)
    onAddress(CODE + 4, call)
end

local frames = 0
CardRecordListener = PCSX.Events.createEventListener('GPU::Vsync', function()
    frames = frames + 1
    if frames >= frameLimit then
        out:write('error the run did not come to its end\n')
        finish(1)
    end
end)
