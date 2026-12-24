-- Measure the frame rate of the game: count the vblanks between two passes
-- of the main loop.
--
-- A pass is one call of `GsSwapDispBuff` from `Game_Main`. The result is the
-- evidence for docs/frame-rate.md. It comes from the disc of the player, so
-- keep it in build/ (CLAUDE.md, rule 1).
--
-- A run with no window. Nobody presses a button, so the run shows the title
-- and the demo. It stops after DS_FRAMES vblanks:
--
--   DS_OUT=build/native/frame-rate-us.txt DS_FRAMES=30000 pcsx-redux.exe ^
--       -no-ui -interpreter -debugger -fastboot -run -iso <cue> ^
--       -dofile tools/native/frame_rate.lua -logfile build/native/frame-rate-us.log
--
-- A run with a window, for a person who plays. Leave out `-no-ui` and set
-- DS_FRAMES=0. The run has no limit: close the window to stop it.
--
-- The script presses no button and changes no memory. It is for the US disc
-- only: the addresses are from config/symbol_addrs.us.txt.
--
-- DS_OUT gets one line for each run of passes that have the same key. The
-- file DS_OUT with ".hist" at the end gets the count of passes for each key.
-- The script writes it again each 300 vblanks, so a run with a window can
-- lose the last 300 vblanks. The key has four parts:
--
--   mode   the mode word (docs/modes.md)
--   ovl    the first word of the code at 0x800B9644. It tells which overlay
--          is in memory, and the script does not know its meaning. A pass
--          with flag 0 is always a battle pass, so its ovl value is the
--          value of the battle overlay.
--   flag   0 when gNormalSpeed is 0 (the main loop then waits 3 vblanks, not 2)
--   delta  the vblanks from the pass before to this pass

local ffi = require('ffi')
local bit = require('bit')

local SWAP = 0x800366C0                              -- GsSwapDispBuff
local MAIN_LO, MAIN_HI = 0x80012F08, 0x80012F08 + 1876  -- Game_Main
local G_MODE, G_FLAG, OVL = 0x8008A780, 0x800884A4, 0x800B9644
local frameLimit = tonumber(os.getenv('DS_FRAMES') or '30000')
local outName = assert(os.getenv('DS_OUT'), 'DS_OUT must name a file')
local out = assert(io.open(outName, 'w'))

local memory = PCSX.getMemPtr()
local function word(address)
    return tonumber(ffi.cast('uint32_t*', memory + bit.band(address, 0x1FFFFF))[0])
end

local frames, last = 0, nil
local hist = {}
local runKey, runLen, runStart = nil, 0, 0

local function writeRun()
    if runKey then
        out:write(string.format('run vblank %6d  %s  x%d\n', runStart, runKey, runLen))
    end
end

local function writeHist()
    local h = assert(io.open(outName .. '.hist', 'w'))
    local keys = {}
    for k in pairs(hist) do keys[#keys + 1] = k end
    table.sort(keys)
    for _, k in ipairs(keys) do
        h:write(string.format('%s  count %d\n', k, hist[k]))
    end
    h:close()
end

-- The breakpoint and the listener must stay in globals: each one ends when
-- Lua frees it.
FrameRateBreakpoint = PCSX.addBreakpoint(SWAP, 'Exec', 4, 'swap', function()
    local ra = tonumber(PCSX.getRegisters().GPR.n.ra)
    if ra < MAIN_LO or ra >= MAIN_HI then
        return true
    end
    if last ~= nil then
        local key = string.format('mode %08x ovl %08x flag %d delta %d',
            word(G_MODE), word(OVL), word(G_FLAG) ~= 0 and 1 or 0, frames - last)
        hist[key] = (hist[key] or 0) + 1
        if key ~= runKey then
            writeRun()
            runKey, runLen, runStart = key, 0, frames
        end
        runLen = runLen + 1
    end
    last = frames
    return true
end)

FrameRateListener = PCSX.Events.createEventListener('GPU::Vsync', function()
    frames = frames + 1
    if frames % 300 == 0 then
        out:flush()
        writeHist()
    end
    if frameLimit > 0 and frames >= frameLimit then
        writeRun()
        out:close()
        writeHist()
        PCSX.quit(0)
    end
end)
