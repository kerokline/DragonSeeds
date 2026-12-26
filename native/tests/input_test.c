/*
 * The test of the input part: controller.c, libpad.c, input_file.c, and libmcrd.c with no
 * memory card.
 *
 *   input-test state FILE           Check the functions with invented input. FILE is a file
 *                                   that the test can write.
 *   input-test cards FILE           Check the lines of an input file for a memory card. FILE
 *                                   is the same, and the test makes FILE.mcd too.
 *   input-test stop CASE FILE       Do something that must stop the program.
 *   input-test record TYPE RECORD   Do the calls of a record from the emulator
 *                                   (tools/native/pad_record.lua), and compare each result
 *                                   and the state of the ports in each vertical blank. TYPE
 *                                   is the controller of the record: digital or dualshock.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "card_file.h"
#include "controller.h"
#include "frame_clock.h"
#include "input_file.h"
#include "libmcrd.h"
#include "libpad.h"
#include "test_disc.h"

void Psx_PadInitDirect(u8 *port0, u8 *port1);
void Psx_PadStartCom(void);
int Psx_PadGetState(int port);
int Psx_PadInfoMode(int port, int term, int offset);
void Psx_PadSetAct(int port, u8 *data, int length);
int Psx_PadSetActAlign(int port, const u8 *data);
void Psx_MemCardInit(int shared);
void Psx_MemCardStart(void);
int Psx_MemCardExist(int channel);
int Psx_MemCardAccept(int channel);
int Psx_MemCardSync(int mode, int *command, int *result);
int Psx_ResetCallback(void);

#define BUFFER 0x22
#define MOST_ERRORS 20
#define MOST_LINE 1000

static int sErrors;
static int sIsTrial; /* only the card calls of a record, with no message */
static u8 sBuffers[CONTROLLER_PORTS][BUFFER];
static u8 sMotors[2];

static void Expect(const char *name, int is, int expected)
{
    if (is != expected) {
        printf("ERROR: %s is 0x%X. It must be 0x%X.\n", name, (unsigned int)is, (unsigned int)expected);
        sErrors++;
    }
}

/* The driver of the cards looks at the two slots in turn. BLANKS more vertical blanks before
   the start change which slot is the next one. */
static void Start(ControllerType first, ControllerType second, int blanks)
{
    Psx_ResetCallback();
    Psx_MemCardInit(1);
    while (blanks-- > 0) {
        Clock_Step();
    }
    if (sIsTrial) {
        Psx_MemCardStart();
        return;
    }
    Controller_Connect(0, first);
    Controller_Connect(1, second);
    Psx_PadInitDirect(sBuffers[0], sBuffers[1]);
    Psx_MemCardStart();
    Psx_PadStartCom();
}

static void Steps(int count)
{
    while (count-- > 0) {
        Clock_Step();
    }
}

/* ------------------------------------------------------------------------- state */

static void WriteFile(const char *path, const char *text)
{
    FILE *file = fopen(path, "w");

    if (file == NULL || fputs(text, file) < 0 || fclose(file) != 0) {
        printf("ERROR: the test cannot write %s.\n", path);
        exit(1);
    }
}

static void CheckPads(void)
{
    static const u8 align[6] = { 0, 1, 0xFF, 0xFF, 0xFF, 0xFF };
    int small, large;

    Start(CONTROLLER_DUALSHOCK, CONTROLLER_DIGITAL, 0);
    Expect("the state before the first answer", Psx_PadGetState(0), 0);
    Controller_SetButtons(1, BUTTON_START | BUTTON_CROSS);
    Steps(20);
    Expect("the state of the DualShock", Psx_PadGetState(0x00), 6);
    Expect("the state of the digital controller", Psx_PadGetState(0x10), 2);
    Expect("the answer of port 2", sBuffers[1][0], 0);
    Expect("the type of port 2", sBuffers[1][1], 0x41);
    Expect("the first buttons", sBuffers[1][2], 0xFF & ~BUTTON_START);
    Expect("the second buttons", sBuffers[1][3], 0xFF & ~(BUTTON_CROSS >> 8));
    Expect("the type", Psx_PadInfoMode(0, 1, 0), 4);
    Expect("the type with functions", Psx_PadInfoMode(0, 2, 0), 4);
    Expect("the mode", Psx_PadInfoMode(0, 3, 0), 0);
    Expect("the number of modes", Psx_PadInfoMode(0, 4, -1), 2);
    Expect("the analog mode", Psx_PadInfoMode(0, 4, 1), 7);
    Expect("a mode that is not there", Psx_PadInfoMode(0, 4, 2), 0);

    /* The motors. */
    Expect("PadSetActAlign for a controller with no settings", Psx_PadSetActAlign(0x10, align), 0);
    Expect("PadSetActAlign", Psx_PadSetActAlign(0, align), 1);
    Expect("PadSetActAlign during a job", Psx_PadSetActAlign(0, align), 0);
    Steps(8);
    Expect("the state after the job", Psx_PadGetState(0), 6);
    sMotors[0] = 1;
    sMotors[1] = 0x80;
    Psx_PadSetAct(0, sMotors, 2);
    Steps(2);
    Controller_GetMotors(0, &small, &large);
    Expect("the small motor", small, 1);
    Expect("the large motor", large, 0x80);
    sMotors[0] = sMotors[1] = 0;
    Steps(2);
    Controller_GetMotors(0, &small, &large);
    Expect("the small motor at the end", small, 0);
    Expect("the large motor at the end", large, 0);

    /* The player removes the controllers. */
    Controller_Connect(0, CONTROLLER_NONE);
    Controller_Connect(1, CONTROLLER_NONE);
    Steps(10);
    Expect("the state with no controller", Psx_PadGetState(0), 0);
    Expect("the answer with no controller", sBuffers[0][0], 0xFF);
    Expect("the type with no controller", Psx_PadInfoMode(0, 1, 0), 0);
    Controller_Connect(0, CONTROLLER_DIGITAL);
    Steps(10);
    Expect("the state of a new controller", Psx_PadGetState(0), 2);
}

static void CheckCards(void)
{
    int command = -1, result = -1;

    Start(CONTROLLER_NONE, CONTROLLER_NONE, 0);
    Expect("MemCardSync with no command", Psx_MemCardSync(1, &command, &result), -1);
    Expect("MemCardExist", Psx_MemCardExist(0), 1);
    Expect("MemCardAccept during a command", Psx_MemCardAccept(0), 0);
    Steps(15);
    Expect("MemCardSync before the end", Psx_MemCardSync(1, &command, &result), 0);
    Steps(1);
    Expect("MemCardSync at the end", Psx_MemCardSync(1, &command, &result), 1);
    Expect("the command", command, 1);
    Expect("the result", result, 1);
    Expect("MemCardSync after the end", Psx_MemCardSync(1, &command, &result), -1);
    Expect("MemCardAccept", Psx_MemCardAccept(0x10), 1);
    Expect("MemCardSync that waits", Psx_MemCardSync(0, &command, &result), 1);
    Expect("the command that waited", command, 2);
    Expect("the result of it", result, 1);
}

static void CheckFile(const char *path)
{
    Start(CONTROLLER_NONE, CONTROLLER_NONE, 0);
    WriteFile(path, "# a comment\nport 1 digital\nport 2 dualshock # one more\n\n"
                    "2 cross+up square\n4 -\n5 out l1\n20 start\n40 end\n");
    Input_Open(path);
    Pad_SetPassFunction(Input_NextPass);
    Psx_PadGetState(0);
    Steps(20);
    Expect("the buttons before the first line", sBuffers[0][2] << 8 | sBuffers[0][3], 0xFFFF);
    Psx_PadGetState(0x10); /* it is not a pass */
    Psx_PadGetState(0);
    Steps(2);
    Expect("the buttons of port 1", sBuffers[0][2] << 8 | sBuffers[0][3], 0xEFBF);
    Expect("the buttons of port 2", sBuffers[1][2] << 8 | sBuffers[1][3], 0xFF7F);
    Psx_PadGetState(0);
    Steps(2);
    Expect("the buttons between two lines", sBuffers[0][2] << 8 | sBuffers[0][3], 0xEFBF);
    Psx_PadGetState(0);
    Steps(2);
    Expect("the buttons at the end of a press", sBuffers[0][2] << 8 | sBuffers[0][3], 0xFFFF);
    Psx_PadGetState(0);
    Steps(8);
    Expect("the port with no controller", sBuffers[0][0], 0xFF);
    Expect("the other port", sBuffers[1][3], 0xFF & ~(BUTTON_L1 >> 8));
    while (!Input_HasEnded()) {
        Psx_PadGetState(0);
        Steps(1);
    }
    Expect("the controller that came back", sBuffers[0][2], 0xFF & ~BUTTON_START);
    Pad_SetPassFunction(NULL);
}

/* The lines for a memory card. The card is a file with a name of its own. */
static void CheckCardLines(const char *path)
{
    char card[MOST_LINE];
    int command, result;

    snprintf(card, sizeof(card), "%s.mcd", path);
    remove(card);
    CardFile_Insert(1, card);
    Start(CONTROLLER_NONE, CONTROLLER_NONE, 0);
    WriteFile(path, "port 1 digital\n1 cross\n2 card2 out\n3 card2 in\n4 end\n");
    Input_Open(path);
    Pad_SetPassFunction(Input_NextPass);
    Psx_PadGetState(0);
    Steps(20);
    Psx_MemCardAccept(0x10);
    Psx_MemCardSync(0, &command, &result);
    Expect("the card before its lines", result, 3);
    Psx_PadGetState(0);
    Steps(2);
    Expect("the buttons after the line of a card", sBuffers[0][3], 0xFF & ~(BUTTON_CROSS >> 8));
    Psx_MemCardExist(0x10);
    Psx_MemCardSync(0, &command, &result);
    Expect("the card that is out", result, 1);
    Psx_PadGetState(0);
    Psx_MemCardExist(0x10);
    Psx_MemCardSync(0, &command, &result);
    Expect("the card that is back", result, 3);
    Pad_SetPassFunction(NULL);
}

/* -------------------------------------------------------------------------- stop */

static int Stop(const char *name, const char *path)
{
    static const char *const cases[][2] = {
        { "button", "port 1 digital\n5 jump\n" },
        { "order", "port 1 digital\n5 up\n5 -\n" },
        { "port", "port 3 digital\n" },
        { "type", "port 1 mouse\n" },
        { "no-controller", "port 1 digital\n5 up down\n" },
        { "words", "port 1 digital\n5 up down left\n" },
        { "after-end", "port 1 digital\n5 end\n6 up\n" },
        { "card", "port 1 digital\n5 card1 up\n" },
    };
    static const u8 parameters[CONTROLLER_PARAMETERS] = { 1 };
    u8 answer[CONTROLLER_ANSWER];
    size_t i;

    if (strcmp(name, "missing") == 0) {
        Input_Open("a folder that is not there/input.txt");
        return 1;
    }
    if (strcmp(name, "no-card") == 0) {
        WriteFile(path, "port 1 digital\n1 card1 out\n");
        Input_Open(path);
        Input_NextPass();
        return 1;
    }
    if (strcmp(name, "command") == 0) {
        Controller_Connect(0, CONTROLLER_DUALSHOCK);
        Controller_Exchange(0, 0x43, parameters, answer);
        Controller_Exchange(0, 0x44, parameters, answer);
        return 1;
    }
    for (i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        if (strcmp(name, cases[i][0]) == 0) {
            WriteFile(path, cases[i][1]);
            Input_Open(path);
        }
    }
    return 1;
}

/* ------------------------------------------------------------------------ record */

static unsigned int ButtonsOf(char *text)
{
    static const char *const names[16] = {
        "select", "l3", "r3", "start", "up", "right", "down", "left",
        "l2", "r2", "l1", "r1", "triangle", "circle", "cross", "square",
    };
    unsigned int buttons = 0;
    char *name;
    int i;

    for (name = strtok(text, "+"); name != NULL; name = strtok(NULL, "+")) {
        for (i = 0; i < 16; i++) {
            if (strcmp(name, names[i]) == 0) {
                buttons |= 1u << i;
            }
        }
    }
    return buttons;
}

/* The state of a port in the format of the record. */
static void PrintPort(char *text, int number)
{
    const PadPort *port = Pad_Port(number);
    int i;

    for (i = 0; i < 8; i++) {
        text += sprintf(text, "%02x", port->buffer[i]);
    }
    text += sprintf(text, ",%02x,%02x,%02x,%02x%02x,%02x,%02x,%02x,%02x%02x%02x%02x,", port->state, port->step,
                    port->type, port->exId & 0xFF, port->exId >> 8, port->command, port->lastCommand, port->failures,
                    port->allFailures & 0xFF, port->allFailures >> 8 & 0xFF, port->allFailures >> 16 & 0xFF,
                    port->allFailures >> 24 & 0xFF);
    for (i = 0; i < CONTROLLER_PARAMETERS; i++) {
        text += sprintf(text, "%02x", port->hasPower[i]);
    }
    *text++ = ',';
    for (i = 0; i < CONTROLLER_PARAMETERS; i++) {
        text += sprintf(text, "%02x", port->align[i]);
    }
    sprintf(text, ",%02x,%02x,%02x,%02x", port->modeCount, port->mode, port->motorKinds, port->setCount);
}

static void Compare(int line, const char *name, const char *is, const char *expected)
{
    if (strcmp(is, expected) != 0) {
        if (sErrors++ < MOST_ERRORS && !sIsTrial) {
            printf("ERROR: line %d: %s is\n  %s. It must be\n  %s.\n", line, name, is, expected);
        }
    }
}

/* The record does not tell which slot is the next one at its start, so BLANKS is 0 or 1. */
static int RecordFrom(const char *type, const char *path, int blanks)
{
    static char text[MOST_LINE], is[MOST_LINE];
    FILE *file = fopen(path, "rb");
    int line = 0, reads = 0, calls = 0, hasStarted = 0;

    if (file == NULL) {
        printf("ERROR: the test cannot read the record %s.\n", path);
        return 1;
    }
    while (fgets(text, sizeof(text), file) != NULL) {
        char *words[8] = { "", "", "", "", "", "", "", "" };
        char *word;
        int count = 0, a, b, c;
        static u8 align[6];

        line++;
        for (word = strtok(text, " \r\n"); word != NULL && count < 8; word = strtok(NULL, " \r\n")) {
            words[count++] = word;
        }
        a = (int)strtoul(words[1], NULL, 16);
        if (strcmp(words[0], "start") == 0) {
            Start(strcmp(type, "dualshock") == 0 ? CONTROLLER_DUALSHOCK : CONTROLLER_DIGITAL, CONTROLLER_NONE,
                  blanks);
            hasStarted = 1;
            continue;
        }
        if (!hasStarted || strcmp(words[0], "error") == 0) {
            printf("ERROR: the record is not correct at line %d.\n", line);
            return 1;
        }
        if (strcmp(words[0], "read") == 0) {
            unsigned int act = (unsigned int)strtoul(words[2], NULL, 16);

            Card_GetState(&a, &b, &c);
            sprintf(is, "%02x,%02x,%02x", a, b, c);
            Compare(line, "the state of the card", is, words[3]);
            Controller_SetButtons(0, ButtonsOf(words[1]));
            sMotors[0] = (u8)(act >> 8);
            sMotors[1] = (u8)act;
            Clock_Step();
            for (a = 0; a < CONTROLLER_PORTS && !sIsTrial; a++) {
                PrintPort(is, a);
                Compare(line, a == 0 ? "port 1" : "port 2", is, words[4 + a]);
            }
            reads++;
            continue;
        }
        calls++;
        if (sIsTrial && (strcmp(words[0], "act") == 0 || strcmp(words[0], "get") == 0 || strcmp(words[0], "align") == 0)) {
            continue;
        }
        if (strcmp(words[0], "act") == 0) {
            Psx_PadSetAct(a, sMotors, atoi(words[2]));
            continue;
        }
        if (strcmp(words[0], "get") == 0) {
            sprintf(is, "%02x", Psx_PadGetState(a));
            Compare(line, "PadGetState", is, words[2]);
        } else if (strcmp(words[0], "align") == 0) {
            for (b = 0; b < 6; b++) {
                char digits[3] = { words[2][b * 2], words[2][b * 2 + 1], '\0' };

                align[b] = (u8)strtoul(digits, NULL, 16);
            }
            sprintf(is, "%02x", Psx_PadSetActAlign(a, align));
            Compare(line, "PadSetActAlign", is, words[3]);
        } else if (strcmp(words[0], "exist") == 0) {
            sprintf(is, "%02x", Psx_MemCardExist(a));
            Compare(line, "MemCardExist", is, words[2]);
        } else if (strcmp(words[0], "accept") == 0) {
            sprintf(is, "%02x", Psx_MemCardAccept(a));
            Compare(line, "MemCardAccept", is, words[2]);
        } else if (strcmp(words[0], "sync") == 0) {
            static int command, result;

            c = Psx_MemCardSync(a, &command, &result);
            sprintf(is, "%08x", (unsigned int)c);
            Compare(line, "MemCardSync", is, words[2]);
            if (c != -1) {
                sprintf(is, "%08x %08x", (unsigned int)command, (unsigned int)result);
                words[4][-1] = ' ';
                Compare(line, "the result of MemCardSync", is, words[3]);
            }
        } else {
            printf("ERROR: the record has the unknown name %s.\n", words[0]);
            return 1;
        }
    }
    fclose(file);
    if (!sIsTrial) {
        printf("%d vertical blanks and %d calls, %d differences.\n", reads, calls, sErrors);
    }
    if (reads == 0 || calls == 0) {
        printf("ERROR: the record has no vertical blank or no call.\n");
        return 1;
    }
    return sErrors != 0;
}

static int Record(const char *type, const char *path)
{
    int blanks;

    sIsTrial = 1;
    blanks = RecordFrom(type, path, 0) != 0;
    sIsTrial = 0;
    sErrors = 0;
    return RecordFrom(type, path, blanks);
}

int main(int argc, char **argv)
{
    TakeDisc(&argc, &argv);
    if (argc == 3 && strcmp(argv[1], "state") == 0) {
        CheckPads();
        CheckCards();
        CheckFile(argv[2]);
        return sErrors != 0;
    }
    if (argc == 3 && strcmp(argv[1], "cards") == 0) {
        CheckCardLines(argv[2]);
        return sErrors != 0;
    }
    if (argc == 4 && strcmp(argv[1], "stop") == 0) {
        return Stop(argv[2], argv[3]);
    }
    if (argc == 4 && strcmp(argv[1], "record") == 0) {
        return Record(argv[2], argv[3]);
    }
    printf("Usage: input-test us|jp state FILE | stop CASE FILE | record TYPE RECORD\n");
    return 2;
}
