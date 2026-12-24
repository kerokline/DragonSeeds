-- Read an input file for the recording scripts, and press its buttons in PCSX-Redux.
--
-- The native program reads the same file with --input. native/platform/input_file.h tells
-- the format. The emulator has the controller from its own settings, so a "port" line is
-- only for the native program. Set the same type in the emulator (docs/native-plan.md,
-- "The input").
--
--   local input = dofile('tools/native/input_file.lua')(path)
--   input.pass()    call it at each PadGetState of port 0. The result is true at the end line.
local BUTTONS = {
    select = 'SELECT', l3 = 'L3', r3 = 'R3', start = 'START', up = 'UP', right = 'RIGHT', down = 'DOWN',
    left = 'LEFT', l2 = 'L2', r2 = 'R2', l1 = 'L1', r1 = 'R1', triangle = 'TRIANGLE', circle = 'CIRCLE',
    cross = 'CROSS', square = 'SQUARE',
}

return function(path)
    local steps = {}
    for line in io.lines(path) do
        local word, value, more = line:gsub('#.*', ''):match('^%s*(%S+)%s+(%S+)%s*(%S*)')
        if word and word ~= 'port' then
            local pass = assert(tonumber(word), 'a line of the input file is not correct: ' .. line)
            assert(more == '', 'only port 1 has a controller in the emulator: ' .. line)
            assert(value ~= 'out', 'the emulator cannot remove its controller: ' .. line)
            steps[#steps + 1] = { pass = pass, value = value }
        end
    end
    local pad, held = PCSX.SIO0.slots[1].pads[1], {}
    local input = { passes = 0, held = '-' }
    local at = 1
    function input.pass()
        input.passes = input.passes + 1
        while steps[at] and steps[at].pass == input.passes do
            local value = steps[at].value
            at = at + 1
            if value == 'end' then
                return true
            end
            for _, button in ipairs(held) do
                pad.clearOverride(button)
            end
            held, input.held = {}, value
            if value ~= '-' then
                for name in value:gmatch('[^+]+') do
                    local constant = assert(BUTTONS[name], 'there is no button ' .. name)
                    held[#held + 1] = PCSX.CONSTS.PAD.BUTTON[constant]
                    pad.setOverride(held[#held])
                end
            end
        end
        return false
    end
    return input
end
