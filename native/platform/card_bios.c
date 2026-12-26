/*
 * The memory card part of the BIOS: the driver of the cards, and the file system on it.
 *
 * The behavior was read from the source of OpenBIOS, the BIOS of PCSX-Redux (MIT license,
 * src/mips/openbios/sio0 and card), and measured there on the two discs
 * (tools/native/card_record.lua). It is not measured on a real PS1. This is our own code.
 *
 * Three things are not the same as there:
 *
 * - The sector 63 is only for a test: the BIOS writes it when it finds a new card, and
 *   nothing reads it. Here that write makes the card known, and it does not change the file.
 *   So a card that the game only reads keeps all its bytes.
 * - A write here has no error, so the code has no list of new sectors for broken ones. It
 *   uses the list that is on the card.
 * - A directory that names a block outside the card stops the program.
 */
#include <string.h>

#include "card_bios.h"
#include "card_file.h"
#include "frame_clock.h"
#include "interrupts.h"
#include "platform.h"

#define BLOCKS 15
#define BLOCK_SIZE 0x2000
#define SECTORS_IN_BLOCK (BLOCK_SIZE / CARD_SECTOR_SIZE)
#define ENTRY_SIZE 0x20
#define NAME_SIZE 20

/* The sectors of the first block. */
#define FIRST_ENTRY 1
#define FIRST_BROKEN 16
#define BROKEN_COUNT 20
#define FIRST_SPARE 36
#define TEST_SECTOR 63

/* The states of a block. A block that is free after a delete keeps its last digit. */
#define BLOCK_FIRST 0x51
#define BLOCK_MIDDLE 0x52
#define BLOCK_LAST 0x53
#define BLOCK_FREE 0xA0
#define BLOCK_FREE_FIRST 0xA1

/* The command of the driver for a slot. */
enum { TRANSFER_NONE, TRANSFER_INFO, TRANSFER_READ, TRANSFER_WRITE };

/* The work of the file system on a slot. */
enum { WORK_NONE, WORK_INFO, WORK_READ, WORK_WRITE, WORK_WRITE_END, WORK_LOAD };

typedef struct {
    int transfer;
    int sector;
    u8 *data;
    int isNew; /* the card tells this until the first write */
    int isOut; /* the player removed the card */
    int work;
    int loadStep; /* the next sector of WORK_LOAD */
    u8 buffer[CARD_SECTOR_SIZE];
    u8 entries[BLOCKS][ENTRY_SIZE]; /* the directory, as it is on the card */
    int broken[BROKEN_COUNT];
} Slot;

static Slot sSlots[CARD_SLOTS];

/* The driver. */
static int sTurn;            /* the slot of the last vertical blank */
static int sHasTransfer;     /* the slot sTurn moves its sector in this frame */
static int sHasNoAnswer;     /* the slot sTurn is empty */
static int sAcceptsNew;      /* the next command does not stop at a new card */
static int sEvents[2];       /* a bit for each event, for each source */
static int sStatus = -1;     /* for a function that waits: the last event, or -1 */

/* The open file. LIBMCRD has one at most. */
static struct {
    int slot; /* -1: no file is open */
    int block;
    int size;
    int sector; /* in the file */
    int sectorsLeft;
    u8 *data;
} sFile = { -1, 0, 0, 0, 0, NULL };

static char sPattern[NAME_SIZE + 1];
static int sLastFound;

/* ------------------------------------------------------------------------ events */

/* The sum has one bit for each event. The library moves it one place to the right. */
static int BitOf(int event)
{
    return event == CARD_EVENT_END ? 1 : event << 1;
}

void CardBios_ClearEvents(void)
{
    sEvents[CARD_FROM_FILES] = sEvents[CARD_FROM_DRIVER] = 0;
}

int CardBios_HasEvent(int source)
{
    return sEvents[source] != 0;
}

int CardBios_TakeEvent(int source)
{
    int events = sEvents[source];

    sEvents[source] = 0;
    return events >> 1;
}

/* ------------------------------------------------------------------- the directory */

static unsigned int EntryState(const u8 *entry)
{
    return entry[0] | (unsigned int)entry[1] << 8 | (unsigned int)entry[2] << 16 | (unsigned int)entry[3] << 24;
}

static int EntrySize(const u8 *entry)
{
    return (int)EntryState(entry + 4);
}

static int EntryNext(const u8 *entry)
{
    return (s16)(entry[8] | entry[9] << 8);
}

static char *EntryName(u8 *entry)
{
    return (char *)entry + 10;
}

static void SetNumber(u8 *place, unsigned int value, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        place[i] = (u8)(value >> i * 8);
    }
}

static void SetEntryState(u8 *entry, unsigned int state)
{
    SetNumber(entry, state, 4);
}

static void SetEntryNext(u8 *entry, int next)
{
    SetNumber(entry + 8, (unsigned int)next, 2);
}

/* The name and the other bytes stay. */
static void FreeEntry(u8 *entry)
{
    SetEntryState(entry, BLOCK_FREE);
    SetNumber(entry + 4, 0, 4);
    SetEntryNext(entry, -1);
}

static void ClearDirectory(Slot *slot)
{
    int i;

    memset(slot->entries, 0, sizeof(slot->entries));
    for (i = 0; i < BROKEN_COUNT; i++) {
        slot->broken[i] = -1;
    }
}

static int IsGood(const Slot *slot)
{
    return slot->buffer[CARD_SECTOR_SIZE - 1] == CardFile_Checksum(slot->buffer);
}

static int HasFormat(const Slot *slot)
{
    return slot->buffer[0] == 'M' && slot->buffer[1] == 'C';
}

static int BlockCount(const u8 *entry)
{
    return EntrySize(entry) / BLOCK_SIZE;
}

/* If a block of the file has the other kind of state (it is free, but the file is not, or the
   opposite), the blocks of the file become free. */
static void CorrectFile(Slot *slot, int index)
{
    u8 *entry = slot->entries[index];
    unsigned int state = EntryState(entry), wrong;
    int left = BlockCount(entry) - 1, next = EntryNext(entry), at = next, count = left;

    if (state != BLOCK_FIRST && state != BLOCK_FREE_FIRST) {
        return;
    }
    wrong = state == BLOCK_FIRST ? 0xA0 : 0x50;
    if (left <= 0 || next == -1) {
        return;
    }
    while ((EntryState(slot->entries[at]) & 0xF0) != wrong) {
        at = EntryNext(slot->entries[at]);
        if (--count < 0 || at == -1) {
            return;
        }
    }
    EntryName(entry)[0] = '\0';
    FreeEntry(entry);
    for (; left > 0 && next != -1; left--) {
        entry = slot->entries[next];
        next = EntryNext(entry);
        FreeEntry(entry);
    }
}

/* Correct the directory after a read: each block that no file has becomes free. The start of
   the BIOS keeps the blocks of a deleted file. */
static void CorrectDirectory(Slot *slot, int keepsDeleted)
{
    int isUsed[BLOCKS] = { 0 };
    int i;

    for (i = 0; i < BLOCKS; i++) {
        int next = EntryNext(slot->entries[i]);

        if (next < -1 || next >= BLOCKS) {
            Platform_Stop("The directory of the memory card in slot %d is damaged. "
                          "The program did not change the card.", (int)(slot - sSlots) + 1);
        }
    }
    for (i = 0; i < BLOCKS; i++) {
        CorrectFile(slot, i);
    }
    for (i = 0; i < BLOCKS; i++) {
        unsigned int state = EntryState(slot->entries[i]);
        int left = BlockCount(slot->entries[i]), next = EntryNext(slot->entries[i]);

        if (state != BLOCK_FIRST && !(keepsDeleted && state == BLOCK_FREE_FIRST)) {
            continue;
        }
        isUsed[i] = 1;
        while (--left > 0 && next != -1) {
            isUsed[next] = 1;
            next = EntryNext(slot->entries[next]);
        }
    }
    for (i = 0; i < BLOCKS; i++) {
        if (!isUsed[i]) {
            FreeEntry(slot->entries[i]);
        }
    }
}

/* ---------------------------------------------------------------------- the driver */

static void StartTransfer(int slot, int transfer, int sector, u8 *data)
{
    if (sSlots[slot].transfer != TRANSFER_NONE) {
        Platform_Stop("The game gave the memory card in slot %d a command before the end of the last one.", slot + 1);
    }
    if (sector < 0 || sector >= CARD_SECTORS) {
        Platform_Stop("The game used the sector %d of the memory card in slot %d. A card has %d sectors.", sector,
                      slot + 1, CARD_SECTORS);
    }
    sSlots[slot].transfer = transfer;
    sSlots[slot].sector = sector;
    sSlots[slot].data = data;
}

/* The place of a sector: the card has a list of the sectors that moved. */
static int PlaceOf(const Slot *slot, int sector)
{
    int i;

    for (i = 0; i < BROKEN_COUNT; i++) {
        if (slot->broken[i] == sector) {
            return FIRST_SPARE + i;
        }
    }
    return sector;
}

static int PlaceInFile(int sector)
{
    const Slot *slot = &sSlots[sFile.slot];
    int block = sFile.block;

    for (; sector >= SECTORS_IN_BLOCK; sector -= SECTORS_IN_BLOCK) {
        block = EntryNext(slot->entries[block]);
        if (block == -1) {
            Platform_Stop("A file on the memory card in slot %d is damaged. It has fewer blocks than its size tells.",
                          sFile.slot + 1);
        }
    }
    return PlaceOf(slot, (block + 1) * SECTORS_IN_BLOCK + sector);
}

/* The end of the work of the file system. */
static void EndWork(Slot *slot, int event)
{
    slot->work = WORK_NONE;
    sEvents[CARD_FROM_FILES] |= BitOf(event);
}

/* One sector of the directory is in the buffer. The order: the first sector, the 15 blocks,
   and the list of broken sectors. A sector with a wrong checksum has no effect. */
static void LoadNext(int number, Slot *slot)
{
    int step = slot->loadStep;
    int i;

    if (step == 0) {
        if (!HasFormat(slot)) {
            sStatus = CARD_EVENT_NEW;
            EndWork(slot, CARD_EVENT_NEW);
            return;
        }
        memset(slot->entries, 0, sizeof(slot->entries));
        for (i = 0; i < BLOCKS; i++) {
            FreeEntry(slot->entries[i]);
        }
    } else if (step < FIRST_BROKEN) {
        if (IsGood(slot)) {
            memcpy(slot->entries[step - FIRST_ENTRY], slot->buffer, ENTRY_SIZE);
        }
        if (step == FIRST_BROKEN - 1) {
            CorrectDirectory(slot, 0);
            for (i = 0; i < BROKEN_COUNT; i++) {
                slot->broken[i] = -1;
            }
        }
    } else if (IsGood(slot)) {
        slot->broken[step - FIRST_BROKEN] = (int)EntryState(slot->buffer);
    }
    if (step == FIRST_BROKEN + BROKEN_COUNT - 1) {
        EndWork(slot, CARD_EVENT_END);
        return;
    }
    slot->loadStep = step + 1;
    StartTransfer(number, TRANSFER_READ, step + 1, slot->buffer);
}

/* The driver ended a command with no error. */
static void OnTransferEnd(int number, Slot *slot)
{
    sStatus = CARD_EVENT_END;
    switch (slot->work) {
    case WORK_NONE:
        break;
    case WORK_INFO:
    case WORK_WRITE_END:
        EndWork(slot, CARD_EVENT_END);
        break;
    case WORK_READ:
    case WORK_WRITE:
        if (--sFile.sectorsLeft > 0) {
            sFile.data += CARD_SECTOR_SIZE;
            StartTransfer(number, slot->work == WORK_READ ? TRANSFER_READ : TRANSFER_WRITE,
                          PlaceInFile(++sFile.sector), sFile.data);
        } else if (slot->work == WORK_READ) {
            EndWork(slot, CARD_EVENT_END);
        } else {
            /* The BIOS asks the card for its state after the last sector. */
            slot->work = WORK_WRITE_END;
            StartTransfer(number, TRANSFER_INFO, 0, NULL);
        }
        break;
    case WORK_LOAD:
        LoadNext(number, slot);
        break;
    }
}

static void OnTransferError(Slot *slot, int event)
{
    slot->transfer = TRANSFER_NONE;
    sStatus = event;
    if (slot->work != WORK_NONE) {
        EndWork(slot, event);
    }
    sEvents[CARD_FROM_DRIVER] |= BitOf(event);
}

/* The card needs a part of the frame for a sector. The end of it comes after the callbacks of
   the vertical blank, and before the next vertical blank. */
static void EndTransfer(void)
{
    Slot *slot = &sSlots[sTurn];
    int transfer = slot->transfer;

    if (!sHasTransfer) {
        return;
    }
    sHasTransfer = 0;
    if (slot->isOut) {
        sHasNoAnswer = 1; /* the card went out during the transfer, so its sector has no effect */
        return;
    }
    if (slot->isNew && !sAcceptsNew) {
        OnTransferError(slot, CARD_EVENT_NEW);
        return;
    }
    sAcceptsNew = 0;
    slot->transfer = TRANSFER_NONE;
    if (transfer == TRANSFER_READ) {
        memcpy(slot->data, CardFile_Sector(sTurn, slot->sector), CARD_SECTOR_SIZE);
    } else if (transfer == TRANSFER_WRITE) {
        slot->isNew = 0;
        if (slot->sector != TEST_SECTOR) {
            CardFile_Write(sTurn, slot->sector, slot->data);
        }
    }
    OnTransferEnd(sTurn, slot);
    sEvents[CARD_FROM_DRIVER] |= BitOf(CARD_EVENT_END);
}

void CardBios_SetOut(int slot, int isOut)
{
    if (!CardFile_IsInserted(slot)) {
        Platform_Stop("The memory card slot %d has no card that can go out or come back.", slot + 1);
    }
    sSlots[slot].isOut = isOut;
    sSlots[slot].isNew = 1;
}

void CardBios_OnVBlank(void)
{
    EndTransfer();
    if (sHasNoAnswer) {
        /* The slot did not answer in the last frame. This takes the turn of a slot. */
        sHasNoAnswer = 0;
        sAcceptsNew = 0;
        OnTransferError(&sSlots[sTurn], CARD_EVENT_TIMEOUT);
        return;
    }
    sTurn = 1 - sTurn;
    if (sSlots[sTurn].transfer != TRANSFER_NONE) {
        if (CardFile_IsInserted(sTurn) && !sSlots[sTurn].isOut) {
            sHasTransfer = 1;
        } else {
            sHasNoAnswer = 1;
        }
    }
}

/* Wait for the end of the command that started last. The result is its event. */
static int Wait(void)
{
    int status;

    while (sStatus < 0) {
        if (!Interrupt_CanOccur()) {
            Platform_Stop("The game waited for a memory card while the interrupts were off.");
        }
        Clock_Step();
        EndTransfer();
    }
    status = sStatus;
    sStatus = -1;
    return status;
}

static int ReadAndWait(int number, int sector)
{
    sStatus = -1;
    StartTransfer(number, TRANSFER_READ, sector, sSlots[number].buffer);
    return Wait();
}

/* Write the buffer, with its checksum. */
static int WriteAndWait(int number, int sector)
{
    Slot *slot = &sSlots[number];

    slot->buffer[CARD_SECTOR_SIZE - 1] = CardFile_Checksum(slot->buffer);
    sStatus = -1;
    StartTransfer(number, TRANSFER_WRITE, sector, slot->buffer);
    return Wait();
}

/* ------------------------------------------------------------------ the file system */

/* Read the full directory, as the BIOS does at its start and for a new card. */
static int InitSlot(int number)
{
    Slot *slot = &sSlots[number];
    int i;

    sAcceptsNew = 1;
    if (ReadAndWait(number, 0) != CARD_EVENT_END || !HasFormat(slot)) {
        ClearDirectory(slot);
        return 0;
    }
    sAcceptsNew = 1;
    WriteAndWait(number, TEST_SECTOR);
    for (i = 0; i < BLOCKS + BROKEN_COUNT; i++) {
        if (ReadAndWait(number, FIRST_ENTRY + i) != CARD_EVENT_END || !IsGood(slot)) {
            ClearDirectory(slot);
            return 0;
        }
        if (i < BLOCKS) {
            memcpy(slot->entries[i], slot->buffer, ENTRY_SIZE);
        } else {
            slot->broken[i - BLOCKS] = (int)EntryState(slot->buffer);
        }
        if (i == BLOCKS - 1) {
            CorrectDirectory(slot, 1);
        }
    }
    return 1;
}

void CardBios_Init(void)
{
    static int hasPower;
    int i, block;

    for (i = 0; i < CARD_SLOTS; i++) {
        Slot *slot = &sSlots[i];

        if (!hasPower) {
            slot->isNew = CardFile_IsInserted(i); /* each card is new when it gets its power */
        }
        slot->work = WORK_NONE;
        memset(slot->entries, 0, sizeof(slot->entries));
        for (block = 0; block < BLOCKS; block++) {
            FreeEntry(slot->entries[block]);
        }
    }
    hasPower = 1;
    for (i = 0; i < CARD_SLOTS; i++) {
        InitSlot(i);
    }
}

/* The functions that wait start with this: is there a card with a format? */
static int CheckCard(int number)
{
    int event = ReadAndWait(number, 0);

    if (event == CARD_EVENT_NEW) {
        return InitSlot(number);
    }
    return event == CARD_EVENT_END && HasFormat(&sSlots[number]);
}

/* Find a file from the block INDEX on. In PATTERN, "?" is one character or none. */
static int FindFile(int number, int index, const char *pattern)
{
    for (; index < BLOCKS; index++) {
        const char *name = EntryName(sSlots[number].entries[index]), *with = pattern;

        if (EntryState(sSlots[number].entries[index]) != BLOCK_FIRST || *name == '\0') {
            continue;
        }
        while (*name != '\0' && (*with == '?' || *with == *name)) {
            name++;
            with++;
        }
        if (*name == '\0' && (*with == '\0' || *with == '?')) {
            return index;
        }
    }
    return -1;
}

void CardBios_StartInfo(int slot)
{
    sSlots[slot].work = WORK_INFO;
    StartTransfer(slot, TRANSFER_INFO, 0, NULL);
}

void CardBios_StartClear(int slot)
{
    sAcceptsNew = 1;
    StartTransfer(slot, TRANSFER_WRITE, TEST_SECTOR, sSlots[slot].buffer);
}

void CardBios_StartLoad(int slot)
{
    sSlots[slot].work = WORK_LOAD;
    sSlots[slot].loadStep = 0;
    StartTransfer(slot, TRANSFER_READ, 0, sSlots[slot].buffer);
}

int CardBios_Open(int slot, const char *name)
{
    int block = FindFile(slot, 0, name);

    if (block < 0) {
        return 0;
    }
    sFile.slot = slot;
    sFile.block = block;
    sFile.size = EntrySize(sSlots[slot].entries[block]);
    return 1;
}

void CardBios_Close(void)
{
    sFile.slot = -1;
}

static void StartFile(int work, int offset, u8 *data, int size)
{
    Slot *slot = &sSlots[sFile.slot];

    /* The PS1 library never ends such a command, or it uses a wrong sector. */
    if (offset < 0 || size < 0 || offset > sFile.size - size) {
        Platform_Stop("The game used the bytes 0x%X to 0x%X of a memory card file. The file has 0x%X bytes.",
                      (unsigned int)offset, (unsigned int)(offset + size), (unsigned int)sFile.size);
    }
    sFile.sector = offset / CARD_SECTOR_SIZE;
    sFile.sectorsLeft = size / CARD_SECTOR_SIZE;
    sFile.data = data;
    if (sFile.sectorsLeft == 0) {
        EndWork(slot, CARD_EVENT_END);
        return;
    }
    slot->work = work;
    StartTransfer(sFile.slot, work == WORK_READ ? TRANSFER_READ : TRANSFER_WRITE, PlaceInFile(sFile.sector), data);
}

void CardBios_StartRead(int offset, u8 *data, int size)
{
    StartFile(WORK_READ, offset, data, size);
}

void CardBios_StartWrite(int offset, u8 *data, int size)
{
    StartFile(WORK_WRITE, offset, data, size);
}

int CardBios_Exists(int slot, const char *name)
{
    return CheckCard(slot) && FindFile(slot, 0, name) >= 0;
}

/* Write the entries that changed: first the other blocks of the file, and then its first
   block. The BIOS asks the card for its state after each of the two parts. */
static void WriteEntries(int number, const int *changed)
{
    Slot *slot = &sSlots[number];
    int part, i;

    for (part = BLOCK_MIDDLE; part >= BLOCK_FIRST; part--) {
        for (i = 0; i < BLOCKS; i++) {
            if (changed[i] == part) {
                memcpy(slot->buffer, slot->entries[i], ENTRY_SIZE);
                WriteAndWait(number, FIRST_ENTRY + i);
            }
        }
        sStatus = -1;
        CardBios_StartInfo(number);
        Wait();
    }
}

int CardBios_Create(int number, const char *name, int blocks)
{
    Slot *slot = &sSlots[number];
    int changed[BLOCKS] = { 0 };
    int i, count = 0, freeCount = 0, last = -1;

    if (!CheckCard(number) || FindFile(number, 0, name) >= 0) {
        return 0;
    }
    for (i = 0; i < BLOCKS; i++) {
        freeCount += (EntryState(slot->entries[i]) & 0xF0) == BLOCK_FREE;
    }
    if (blocks <= 0) {
        Platform_Stop("The game made a memory card file with %d blocks.", blocks);
    }
    if (blocks > freeCount) {
        return 0;
    }
    for (i = 0; count < blocks; i++) {
        u8 *entry = slot->entries[i];

        if ((EntryState(entry) & 0xF0) != BLOCK_FREE) {
            continue;
        }
        if (count == 0) {
            SetEntryState(entry, BLOCK_FIRST);
            SetNumber(entry + 4, (unsigned int)blocks * BLOCK_SIZE, 4);
            strncpy(EntryName(entry), name, NAME_SIZE);
            changed[i] = BLOCK_FIRST;
        } else {
            SetEntryNext(slot->entries[last], i);
            SetEntryState(entry, BLOCK_MIDDLE);
            changed[i] = BLOCK_MIDDLE;
        }
        last = i;
        if (++count == blocks) {
            SetEntryNext(entry, -1);
            if (blocks > 1) {
                SetEntryState(entry, BLOCK_LAST);
            }
        }
    }
    WriteEntries(number, changed);
    return 1;
}

int CardBios_Erase(int number, const char *name)
{
    Slot *slot = &sSlots[number];
    int changed[BLOCKS] = { 0 };
    int index, left;
    u8 *entry;

    if (!CheckCard(number)) {
        return 0;
    }
    index = FindFile(number, 0, name);
    if (index < 0) {
        return 0;
    }
    entry = slot->entries[index];
    SetEntryState(entry, BLOCK_FREE_FIRST);
    changed[index] = BLOCK_FIRST;
    for (left = BlockCount(entry) - 1; left > 0; left--) {
        unsigned int state;

        index = EntryNext(entry);
        if (index == -1) {
            break;
        }
        entry = slot->entries[index];
        state = EntryState(entry);
        if (state != (EntryNext(entry) == -1 ? BLOCK_LAST : BLOCK_MIDDLE)) {
            break;
        }
        SetEntryState(entry, state - BLOCK_FIRST + BLOCK_FREE_FIRST);
        changed[index] = BLOCK_MIDDLE;
    }
    WriteEntries(number, changed);
    return 1;
}

/* An error of a sector does not stop the function: the events have it. */
void CardBios_Format(int number)
{
    Slot *slot = &sSlots[number];
    int i;

    memset(slot->buffer, 0, CARD_SECTOR_SIZE);
    slot->buffer[0] = 'M';
    slot->buffer[1] = 'C';
    sAcceptsNew = 1;
    WriteAndWait(number, 0);
    memset(slot->entries, 0, sizeof(slot->entries));
    for (i = 0; i < BLOCKS; i++) {
        FreeEntry(slot->entries[i]);
        memcpy(slot->buffer, slot->entries[i], ENTRY_SIZE);
        WriteAndWait(number, FIRST_ENTRY + i);
    }
    for (i = 0; i < BROKEN_COUNT; i++) {
        slot->broken[i] = -1;
        memset(slot->buffer, 0xFF, 4);
        WriteAndWait(number, FIRST_BROKEN + i);
    }
}

int CardBios_NextFile(int number, CardFileInfo *info)
{
    int index = FindFile(number, sLastFound + 1, sPattern);
    u8 *entry;

    if (index < 0) {
        return 0;
    }
    sLastFound = index;
    entry = sSlots[number].entries[index];
    memset(info, 0, sizeof(*info));
    memcpy(info->name, EntryName(entry), NAME_SIZE);
    /* The BIOS writes the name after the state. The end of a name with 20 characters is on the
       first byte of the state. */
    info->state = strlen(info->name) == NAME_SIZE ? 0 : EntryState(entry) & 0xF0;
    info->size = EntrySize(entry);
    info->sector = (index + 1) * SECTORS_IN_BLOCK;
    return 1;
}

int CardBios_FirstFile(int number, const char *pattern, CardFileInfo *info)
{
    int length = 0;

    if (!CheckCard(number)) {
        return 0;
    }
    memset(sPattern, '\0', sizeof(sPattern));
    while (length < NAME_SIZE && pattern[length] != '\0' && pattern[length] != '*') {
        sPattern[length] = pattern[length];
        length++;
    }
    if (length == 0 || pattern[length] == '*') {
        memset(sPattern + length, '?', (size_t)(NAME_SIZE - length));
    }
    sLastFound = -1;
    return CardBios_NextFile(number, info);
}
