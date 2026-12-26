-- Read an input file for the recording scripts, and press its buttons in PCSX-Redux.
--
-- The native program reads the same file with --input. native/platform/input_file.h tells
-- the format. The emulator has the controllers from its own settings, so a "port" line is
-- only for the native program. Set the same types in the emulator (docs/native-plan.md,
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
    local steps, ports = {}, 0
    for line in io.lines(path) do
        local word, value, second, more = line:gsub('#.*', ''):match('^%s*(%S+)%s+(%S+)%s*(%S*)%s*(%S*)')
        if word == 'port' then
            local port = assert(tonumber(value), 'a line of the input file is not correct: ' .. line)
            ports = math.max(ports, port)
        elseif value == 'card1' or value == 'card2' then
            local pass = assert(tonumber(word), 'a line of the input file is not correct: ' .. line)
            assert(more == '' and (second == 'out' or second == 'in'), 'a card goes out or in: ' .. line)
            steps[#steps + 1] = { pass = pass, card = value:sub(-1), isIn = second == 'in' }
        elseif word then
            local pass = assert(tonumber(word), 'a line of the input file is not correct: ' .. line)
            assert(more == '' and (second == '' or ports == 2), 'there are too many words in the line: ' .. line)
            assert(value ~= 'out' and second ~= 'out', 'the emulator cannot remove its controller: ' .. line)
            steps[#steps + 1] = { pass = pass, values = { value, second } }
        end
    end
    local held = { {}, {} }
    local input = { passes = 0, held = '-' }
    local at = 1
    function input.pass()
        input.passes = input.passes + 1
        while steps[at] and steps[at].pass == input.passes do
            local step = steps[at]
            local values = step.values or {}
            at = at + 1
            if step.card then
                PCSX.settings.emulator['Mcd' .. step.card .. 'Inserted'] = step.isIn
                return false
            end
            if values[1] == 'end' then
                return true
            end
            input.held = values[1]
            for port = 1, ports do
                local pad, value = PCSX.SIO0.slots[port].pads[1], values[port]
                for _, button in ipairs(held[port]) do
                    pad.clearOverride(button)
                end
                held[port] = {}
                if value ~= '-' and value ~= '' then
                    for name in value:gmatch('[^+]+') do
                        local constant = assert(BUTTONS[name], 'there is no button ' .. name)
                        held[port][#held[port] + 1] = PCSX.CONSTS.PAD.BUTTON[constant]
                        pad.setOverride(held[port][#held[port]])
                    end
                end
            end
        end
        return false
    end
    return input
end
