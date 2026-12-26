#!/usr/bin/env python3
"""Make a memory card with an invented save, for the runs that need one.

    python3 tools/native/card_make.py --version us --player 1 OUT.mcd

The native program (--card1, --card2) and PCSX-Redux use the same file. All numbers of the
save are invented. No number comes from a disc, except the product code in the file name.
Give the two runs that you compare a copy each, because the game writes on its cards.

--player selects the save. All saves have some weapons, reflectors and money.

- 1 and 2: the two-player modes. Three dragons that can fight, one dragon with no weapon, and
  two empty slots between them.
- 3: the shops and the Training Center. As 1, and the junk shop offers a weapon or a reflector.
- 4: the Clone Lab with no active dragon and an empty Nursery, for breeding.
- 5: the Clone Lab with no active dragon and a dragon in the Nursery that is ready.
- 6: the tournament and the wager place. A strong dragon, one rank below rank A of the Baby
  division.
- 7: the two events of the WDC. A strong dragon with rank C of the WDC.
- 8: the last WDC match after the two events, and the forest. A strong adult dragon.
- 9: the home. Trophies, ten champions, and a dragon that leaves after 3 hours.
- 10: a dragon that loses each battle.
- 11: the card in slot 2 for the forest. It has no save of this game.
- 12: the title defense. The dragon of 8 is the WDC champion.
- 13: a player with 5 money. The junk shop offers a weapon or a reflector. The home has one
  weapon and one reflector that the player has only once.
- 14: the trophy that the junk shop wants. The dragon is the champion of the Fighter division.
- 15: the Biobank. A player with 5 money, a dragon with no gear, and a weak dragon in a cell.
- 16: the Junior division. The dragon of 6, one rank below rank A.
- 17: the Fighter division. The dragon of 6, one rank below rank A. The save has the trophy of
  that rank, so a win makes the junk shop want it.
- 18: the WDC. The dragon of 1 with rank D of the WDC. It loses.
- 19: the first rank of the Fighter division. The dragon is the champion of the Junior division.
  It has almost no strength and much speed, so it can lose at the time out and stay alive.
- 20, 21 and 22: the tournament refuses the dragon. It has no gear, it is wild, or it is in a
  cocoon.
- 23: a full card with no save of this game. It has 15 files of invented games.
- 24: a full card with 8 saves of this game and 7 files of invented games. Each save has another
  name for the player, and it is the save of 1 in all other things.

The card has these files:

- One save of this game, except with 11, 23 and 24. The card of 11 is also the card for the first save of a new game.
- With 1 and 2, four files with the names of invented games. The team battle (JOB/CM.X) makes its teams
  from the numbers in the names of the files (docs/two-player.md). The forest selects its
  dragons from them (docs/forest.md). One number of 11 is a real product number, which gives
  a special dragon.

The layout of the save block comes from the C (SaveData in include/exe_types.h).
docs/save.md tells the file: two copies of the block, each with a checksum.
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gendata  # noqa: E402
import textcodec  # noqa: E402

BSS = {"us": "src/main/bss.c", "jp": "src/main/bss_jp.c"}
PRODUCT = {"us": "BASLUS-00734", "jp": "BISLPS-01514"}
SECTOR, BLOCK, CARD = 0x80, 0x2000, 0x20000
SECOND_COPY = 0x1000
OTHER_GAMES = {1: (10207, 20411, 30817, 40913), 2: (11503, 21701, 31907, 42101)}   # the others have none

SPECIAL_PRODUCT = {"us": 402, "jp": 1000}      # one of the products of gForestProductIds

# slot, name, species, type, stage, path, weapon, reflector, HP, muscle, speed, special
DRAGONS = {
    1: [(0, "ALPHA", 0, 0, 2, 0, 2, 2, 160, 60, 70, 100),
        (1, "BRAVO", 3, 1, 3, 7, 11, 12, 240, 90, 50, 120),
        (4, "CEDAR", 6, 2, 1, 6, 100, 78, 90, 40, 40, 60),
        (5, "DELTA", 5, 2, 2, 6, 20, 30, 200, 70, 80, 90)],
    2: [(0, "ECHO", 1, 1, 2, 6, 5, 3, 20, 50, 60, 80),
        (2, "FLINT", 4, 0, 3, 1, 33, 25, 35, 80, 65, 110),
        (3, "GRANIT", 7, 2, 1, 0, 100, 78, 100, 45, 35, 70),
        (6, "HAZEL", 2, 1, 2, 0, 40, 41, 25, 65, 75, 95)],
}
NURSERY = 17                # the slot of the dragon in the Nursery
# The opponent in a virtual battle is a copy of the dragon. A low HP makes the battle short.
DRAGONS[3] = [DRAGONS[1][0][:8] + (20,) + DRAGONS[1][0][9:]] + DRAGONS[1][1:]
DRAGONS[4] = DRAGONS[1][1:]
DRAGONS[5] = DRAGONS[4] + [(NURSERY, "ECHO", 1, 1, 0, 0, 100, 78, 100, 45, 35, 70)]
DAYS_IN_NURSERY = 2         # 0 is a dragon that is not ready
SEEN_THE_LAB = 0xF800       # SaveData.unkC44: the first visits to the rooms of the Lab
JUNK_SHOP_HAS_GEAR = 1      # SaveData.unk238
SEEN_THE_JUNK_SHOP = 0x8000 # SaveData.unkC48: the first visit, which clears unk238
# The runs that must win have a strong dragon, and the run that must lose has a weak one.
STRONG = [(0, "ALPHA", 0, 0, 3, 7, 60, 60, 999, 999, 999, 999)] + DRAGONS[1][1:]
DRAGONS.update({6: STRONG, 7: STRONG, 8: STRONG, 12: STRONG,
                9: [(0, "ALPHA", 0, 0, 4, 0, 2, 2, 160, 60, 70, 100)] + DRAGONS[1][1:],
                10: [(0, "ALPHA", 0, 0, 2, 0, 2, 2, 5, 1, 1, 1)] + DRAGONS[1][1:]})
NO_WEAPON, NO_REFLECTOR = 100, 78
WEAK_CELL = 2               # the slot of the weak dragon of 15
POOR = 5                    # less than the price of all weapons, reflectors and items
DRAGONS.update({13: DRAGONS[1], 14: STRONG,
                15: [DRAGONS[1][0][:6] + (NO_WEAPON, NO_REFLECTOR) + DRAGONS[1][0][8:],
                     (WEAK_CELL, "ECHO", 0, 0, 2, 0, 2, 2, 5, 1, 1, 1)] + DRAGONS[1][1:]})
DRAGONS.update({16: STRONG, 17: STRONG, 18: DRAGONS[1],
                19: [(0, "ALPHA", 0, 0, 2, 0, 2, 2, 500, 1, 999, 1)] + DRAGONS[1][1:]})
NO_GEAR = DRAGONS[1][0][:6] + (NO_WEAPON, NO_REFLECTOR) + DRAGONS[1][0][8:]
DRAGONS.update({20: [NO_GEAR] + DRAGONS[1][1:], 21: DRAGONS[1], 22: DRAGONS[1]})
WILD = 2                    # DragonRec.kind (docs/tournament.md, "The menu")
IN_COCOON = 0               # DragonRec.awake
BLOCKS = 15                 # the blocks of a card that files can use
SAVES_ON_FULL_CARD = 8      # more than the 6 lines of the list
JUNK_SHOP_WANTS_TROPHY = 2  # SaveData.unk238: the tournament sets it for the champion
DIVISION_AND_RANK = {6: (3, 1), 7: (0, 2), 8: (0, 1), 10: (3, 5), 12: (0, 0), 14: (1, 0),
                     16: (2, 1), 17: (1, 1), 18: (0, 3), 19: (2, 0)}   # docs/tournament.md
SEEN_THE_WDC_EVENTS = 0x3F  # SaveData.unkC4E: the first visit and the two events
STAGE_LENGTHS = (5, 5, 5, 6)    # the dragon of 9 leaves at the age 21
LAST_STEP_OF_THE_DAY = 5    # DragonRec.age[1]: 6 steps of 3 hours are one day of age
CHAMPIONS = 10
NAMES = {1: "ANNA", 2: "BENNO", 3: "ANNA", 4: "ANNA", 5: "ANNA", 6: "ANNA", 7: "ANNA", 8: "ANNA",
         9: "ANNA", 10: "ANNA", 12: "ANNA", 13: "ANNA", 14: "ANNA", 15: "ANNA",
         16: "ANNA", 17: "ANNA", 18: "ANNA", 19: "ANNA", 20: "ANNA", 21: "ANNA", 22: "ANNA"}
# The JP text has no Latin letters of this form. These names are kana, in the same order.
JP_NAMES = {"ANNA": "アンナ", "BENNO": "ベンノ", "ALPHA": "アルハ", "BRAVO": "フラホ", "CEDAR": "シタル",
            "DELTA": "テルタ", "ECHO": "エコ", "FLINT": "フリント", "GRANIT": "クラニト", "HAZEL": "ヘセル"}
SOUND_OPTIONS = (0, 0x7F, 0x7F, 0)     # as src/main/80017F34.c: the volume of the music and of the effects
MONEY = {2: 23400, 13: POOR, 15: POOR}     # the others have 54300


class Block:
    """The bytes of a SaveData. put() writes one member."""

    def __init__(self, version):
        source = gendata.Source(BSS[version], version, os.environ.get("CPP", "clang -E"))
        self.version, self.kind = version, source.declared["gSave"].elem
        self.data = bytearray(self.kind.size)

    def put(self, path, value):
        found = gendata.part_of(self.kind, path)
        if not found:
            raise gendata.Error(f"SaveData has no {path}")
        kind, at = found
        self.data[at:at + kind.size] = value.to_bytes(kind.size, "little", signed=kind.signed)

    def text(self, path, text):
        kind, _at = gendata.part_of(self.kind, path)
        codes = textcodec.encode(JP_NAMES[text] if self.version == "jp" else text, self.version)
        for i, code in enumerate(codes[:kind.count]):
            self.put(f"{path}[{i}]", code)

    def sealed(self):
        self.data[-1] = 0
        self.data[-1] = sum(self.data) & 0xFF
        return bytes(self.data)


def save_block(version, player, name=None):
    block = Block(version)
    for i, byte in enumerate(b"SC\x13\x01"):
        block.put(f".magic[{i}]", byte)
    block.text(".unk200", name or NAMES[player])
    block.put(".unk224", MONEY.get(player, 54300))
    for i, value in enumerate((3, 5, 7 + player, 9)):
        block.put(f".unk228[{i}]", value)
    for i, value in enumerate(SOUND_OPTIONS):
        block.put(f".unkFE3.unk0[{i}]", value)
    for item in (2, 11, 33, 40, 57):
        block.put(f".unk239[{item + player}]", player)
    for item in (3, 25, 41):
        block.put(f".unk29D[{item + player}]", 1)
    for slot, name, species, kind, stage, path, weapon, reflector, hp, muscle, speed, special in DRAGONS[player]:
        d = f".unk320[{slot}]"
        block.text(d + ".name", name)
        for member, value in (
                ("kind", 1), ("species", species), ("type", kind), ("awake", 1), ("age[0]", 20 + slot),
                ("stage[0]", stage), ("stage[1]", path), ("rank[0]", slot % 3), ("rank[1]", 1),
                ("unk2C[0]", 9), ("unk2C[1]", 5), ("unk2C[2]", 3), ("unk2C[3]", 2), ("unk2C[4]", 1),
                ("unk36", 40), ("unk38", 25), ("unk3A", hp), ("unk3E", speed), ("unk42", muscle),
                ("unk46", special), ("unk4A", 1), ("unk4E", 1), ("unk52", 1), ("unk56", 1), ("unk5A", 1),
                ("greetBits", 1), ("wisdom", 30), ("attacks", 6), ("unk66", slot % 3),
                ("gear[0].unk0", weapon), ("gear[1].unk0", reflector)):
            block.put(f"{d}.{member}", value)
    if player in (3, 13):
        block.put(".unk238", JUNK_SHOP_HAS_GEAR)
        block.put(".unkC48", SEEN_THE_JUNK_SHOP)
    if player == 13:
        block.put(f".unk239[{2 + player}]", 1)
        block.put(f".unk29D[{3 + player}]", 1)
    if player == 14:
        block.put(".unk238", JUNK_SHOP_WANTS_TROPHY)
        block.put(".unkC48", SEEN_THE_JUNK_SHOP)
    if player == 17:
        block.put(".unkFD4[0][0]", 1)     # the trophy of rank A of the Fighter division
    if player == 15:
        block.put(".unkC48", SEEN_THE_JUNK_SHOP)
        for i, value in enumerate(DIVISION_AND_RANK[10]):
            block.put(f".unk320[{WEAK_CELL}].rank[{i}]", value)
    if player == 21:
        block.put(".unk320[0].kind", WILD)
    if player == 22:
        block.put(".unk320[0].awake", IN_COCOON)
    if player in (4, 5):
        block.put(".unkC44", SEEN_THE_LAB)
    if player == 5:
        block.put(f".unk320[{NURSERY}].age[0]", DAYS_IN_NURSERY)
    if player in DIVISION_AND_RANK:
        for i, value in enumerate(DIVISION_AND_RANK[player]):
            block.put(f".unk320[0].rank[{i}]", value)
    if player in (8, 12):
        block.put(".unkC4E", SEEN_THE_WDC_EVENTS)
    if player == 9:
        block.put(".unk320[0].age[1]", LAST_STEP_OF_THE_DAY)
        for i, value in enumerate(STAGE_LENGTHS):
            block.put(f".unk320[0].stageDays[{i}]", value)
        for i in range(0, 15, 2):
            block.put(f".unkFD4[{i // 5}][{i % 5}]", 1)
        names = [name for _slot, name, *_rest in DRAGONS[1] + DRAGONS[2]]
        for i in range(CHAMPIONS):
            champion = f".unkC54[{i}]"
            block.text(champion + ".unk0", names[i % len(names)])
            block.put(champion + ".unk20", 20 + i)
            block.put(champion + ".unk22", i % 8)
            for j, value in enumerate((3, 1 + i, 2 + i, 9)):
                block.put(f"{champion}.unk24[{j}]", value)
            block.put(champion + ".unk34", 1)
    return block.sealed()


def save_file(version, player, name=None):
    block = save_block(version, player, name)
    return block.ljust(SECOND_COPY, b"\0") + block


def sector(data):
    data = data.ljust(SECTOR - 1, b"\0")
    check = 0
    for byte in data:
        check ^= byte
    return data + bytes([check])


def entry(state, size=0, name=b""):
    return sector(state.to_bytes(4, "little") + size.to_bytes(4, "little") + b"\xff\xff" + name)


def make_card(files):
    """FILES is [(name, data)], one block for each file."""
    frames = [sector(b"MC")]
    frames += [entry(0x51, BLOCK, name.encode()) for name, _data in files]
    frames += [entry(0xA0)] * (16 - len(frames))
    frames += [sector(b"\xff\xff\xff\xff" + bytes(4) + b"\xff\xff")] * 20      # no bad sectors
    frames += [bytes(SECTOR)] * (63 - len(frames)) + [sector(b"MC")]
    card = b"".join(frames) + b"".join(data.ljust(BLOCK, b"\0") for _name, data in files)
    return card.ljust(CARD, b"\0")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--version", choices=("us", "jp"), required=True)
    parser.add_argument("--player", type=int, choices=range(1, 25), required=True)
    parser.add_argument("out")
    args = parser.parse_args()
    files = []
    try:
        if args.player in DRAGONS:
            files.append((f"{PRODUCT[args.version]}TEST{args.player}", save_file(args.version, args.player)))
        if args.player == 24:
            for i, name in enumerate(list(JP_NAMES)[:SAVES_ON_FULL_CARD]):
                files.append((f"{PRODUCT[args.version]}FULL{i}", save_file(args.version, 1, name)))
    except (gendata.Error, ValueError) as error:
        sys.exit(f"card_make.py: {error}")
    numbers = OTHER_GAMES.get(args.player, ())
    if args.player in (23, 24):
        numbers = [10000 + 101 * i for i in range(BLOCKS - len(files))]
    if args.player == 11:
        numbers = (10207, 20411, SPECIAL_PRODUCT[args.version])
    files += [(f"{PRODUCT[args.version][:7]}{number:05}GAME", b"") for number in numbers]
    with open(args.out, "wb") as f:
        f.write(make_card(files))


if __name__ == "__main__":
    main()
