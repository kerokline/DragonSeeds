/*
 * The input file (input_file.h).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "card_bios.h"
#include "controller.h"
#include "input_file.h"
#include "platform.h"

#define MOST_LINE 200

typedef struct {
    int out;
    unsigned int buttons;
} Held;

typedef struct {
    unsigned int pass;
    int ends;
    int cardSlot; /* 1 or 2: the line is for a card. 0: it is for the buttons */
    int cardIsOut;
    Held held[CONTROLLER_PORTS];
} Step;

static const char *const sNames[16] = {
    "select", "l3", "r3", "start", "up", "right", "down", "left",
    "l2", "r2", "l1", "r1", "triangle", "circle", "cross", "square",
};

static ControllerType sTypes[CONTROLLER_PORTS];
static int sIsOut[CONTROLLER_PORTS];
static Step *sSteps;
static size_t sCount, sNext;
static unsigned int sPass;
static int sHasEnded;

static void Wrong(const char *path, int line, const char *why) PLATFORM_NORETURN;

static void Wrong(const char *path, int line, const char *why)
{
    Platform_Stop("The line %d of the input file %s is not correct. %s", line, path, why);
}

static int ReadHeld(char *text, Held *held)
{
    char *name;
    int i;

    held->out = strcmp(text, "out") == 0;
    held->buttons = 0;
    if (held->out || strcmp(text, "-") == 0) {
        return 1;
    }
    for (name = strtok(text, "+"); name != NULL; name = strtok(NULL, "+")) {
        for (i = 0; i < 16 && strcmp(name, sNames[i]) != 0; i++) {
        }
        if (i == 16) {
            return 0;
        }
        held->buttons |= 1u << i;
    }
    return held->buttons != 0;
}

static void ReadPort(const char *path, int line, char **words, int count)
{
    int port = count == 3 && strlen(words[1]) == 1 ? words[1][0] - '1' : -1;

    if (port < 0 || port >= CONTROLLER_PORTS || sCount != 0 || sTypes[port] != CONTROLLER_NONE) {
        Wrong(path, line, "Give each port one time, before the first pass.");
    }
    if (strcmp(words[2], "digital") == 0) {
        sTypes[port] = CONTROLLER_DIGITAL;
    } else if (strcmp(words[2], "dualshock") == 0) {
        sTypes[port] = CONTROLLER_DUALSHOCK;
    } else {
        Wrong(path, line, "A controller is digital or dualshock.");
    }
    Controller_Connect(port, sTypes[port]);
}

static void ReadStep(const char *path, int line, char **words, int count)
{
    Step step;
    char *end;
    int port;

    memset(&step, 0, sizeof(step));
    step.pass = (unsigned int)strtoul(words[0], &end, 10);
    if (words[0][0] < '0' || words[0][0] > '9' || *end != '\0' ||
        step.pass <= (sCount != 0 ? sSteps[sCount - 1].pass : 0)) {
        Wrong(path, line, "Each pass must be a number larger than the one before.");
    }
    if (sCount != 0 && sSteps[sCount - 1].ends) {
        Wrong(path, line, "The end must be the last line.");
    }
    if (count < 2) {
        Wrong(path, line, "Give the buttons after the pass.");
    }
    step.ends = strcmp(words[1], "end") == 0;
    if (strcmp(words[1], "card1") == 0 || strcmp(words[1], "card2") == 0) {
        if (count != 3 || (strcmp(words[2], "out") != 0 && strcmp(words[2], "in") != 0)) {
            Wrong(path, line, "A card goes out or in.");
        }
        step.cardSlot = words[1][4] - '0';
        step.cardIsOut = strcmp(words[2], "out") == 0;
    }
    for (port = 0; port < CONTROLLER_PORTS && !step.ends && step.cardSlot == 0 && port + 1 < count; port++) {
        if (sTypes[port] == CONTROLLER_NONE) {
            Wrong(path, line, "It has buttons for a port with no controller.");
        }
        if (!ReadHeld(words[port + 1], &step.held[port])) {
            Wrong(path, line, "It has a button that this program does not know.");
        }
    }
    sSteps = realloc(sSteps, (sCount + 1) * sizeof(*sSteps));
    if (sSteps == NULL) {
        Platform_Stop("There is not sufficient memory for the input file.");
    }
    sSteps[sCount++] = step;
}

void Input_Open(const char *path)
{
    FILE *file = fopen(path, "r");
    char text[MOST_LINE];
    int line = 0;

    if (file == NULL) {
        Platform_Stop("The program cannot read the input file %s.", path);
    }
    while (fgets(text, sizeof(text), file) != NULL) {
        char *words[4];
        char *word;
        int count = 0;

        line++;
        if (strlen(text) == sizeof(text) - 1) {
            Wrong(path, line, "The line is too long.");
        }
        text[strcspn(text, "#\r\n")] = '\0';
        for (word = strtok(text, " \t"); word != NULL; word = strtok(NULL, " \t")) {
            if (count == 3) {
                Wrong(path, line, "It has too many words.");
            }
            words[count++] = word;
        }
        if (count == 0) {
            continue;
        }
        if (strcmp(words[0], "port") == 0) {
            ReadPort(path, line, words, count);
        } else {
            ReadStep(path, line, words, count);
        }
    }
    fclose(file);
}

void Input_NextPass(void)
{
    int port;

    sPass++;
    if (sNext == sCount || sSteps[sNext].pass != sPass) {
        return;
    }
    if (sSteps[sNext].ends) {
        sHasEnded = 1;
    } else if (sSteps[sNext].cardSlot != 0) {
        CardBios_SetOut(sSteps[sNext].cardSlot - 1, sSteps[sNext].cardIsOut);
    } else {
        for (port = 0; port < CONTROLLER_PORTS; port++) {
            const Held *held = &sSteps[sNext].held[port];

            if (held->out != sIsOut[port]) {
                Controller_Connect(port, held->out ? CONTROLLER_NONE : sTypes[port]);
                sIsOut[port] = held->out;
            }
            Controller_SetButtons(port, held->buttons);
        }
    }
    sNext++;
}

int Input_HasEnded(void)
{
    return sHasEnded;
}
