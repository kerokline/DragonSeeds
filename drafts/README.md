# Drafts

This folder holds C drafts of functions that do not match yet. It also
holds the notes of the matching lanes.

A draft is our own C. It is not game data. The build does not compile this
folder: `make` reads only `src/`.

## Rules

- One file for each function: `<disc>/<image>/<US address>.c`. A JP draft
  keeps the US address as its file name, as the files in `src/` do.
- The first line of a draft is a comment. It gives the number of
  differences and the first difference.
- A difference count comes from the compare script of one lane. Compare a
  count only with counts of the same lane. Only `make` proves a match.
- Do not put a disassembly listing in a draft or in a note.
- When a function matches, move its draft to `src/`, add its segment to
  the config, and delete the file here.
- When you stop work on a function, save your best draft here. Change the
  first line.

## How to use a draft

Compile a draft and compare it with the retail code:

```
python3 tools/match/try.py drafts/us/sm/800CCD78.c --aligned
```

Run it in WSL or Linux from the repo root, after `make`.

[`tools/match/README.md`](../tools/match/README.md) shows the other tools.
[`docs/matching.md`](../docs/matching.md) has the lessons and the open
blockers. The trace docs in [`docs/`](../docs/README.md) show what each
function does.

A draft can use a name that is older than the symbol files. Names from
the trace pass of 2026-12-20 are applied.

## US drafts

All addresses are US. "Differences" is the count from
`tools/match/try.py --aligned -q` on 2026-12-20, so these counts can be
compared. The rows of the pilot and of rounds 10 to 13 are from 2026-12-21. The count in the first line of a file is from the script of its
lane, and it can be different. The last column gives the round and the
lane that made the draft.

| Image | Function | Differences | File | From |
|---|---|---|---|---|
| Exe | `0x8001365C` | 2 | [`us/main/8001365C.c`](us/main/8001365C.c) | round 5, lane `exe` |
| Exe | `0x80015388` | 21 | [`us/main/80015388.c`](us/main/80015388.c) | round 5, lane `exe` |
| Exe | `0x80017104` | 367 | [`us/main/80017104.c`](us/main/80017104.c) | round 4, lane `exe-a` |
| Exe | `0x80018218` | 6 | [`us/main/80018218.c`](us/main/80018218.c) | round 5, lane `exe` |
| Exe | `0x80019130` | 35 | [`us/main/80019130.c`](us/main/80019130.c) | round 4, lane `exe-b` |
| Exe | `0x800199AC` | 39 | [`us/main/800199AC.c`](us/main/800199AC.c) | round 4, lane `exe-b` |
| Exe | `0x8001A1E4` | 207 | [`us/main/8001A1E4.c`](us/main/8001A1E4.c) | round 4, lane `exe-b` |
| Exe | `0x8001B06C` | 5 | [`us/main/8001B06C.c`](us/main/8001B06C.c) | round 5, lane `exe` |
| `JOB/CM.X` | `0x8009DF18` | 31 | [`us/cm/8009DF18.c`](us/cm/8009DF18.c) | round 13, lane `cd-2` |
| `JOB/CM.X` | `0x8009F830` | 22 | [`us/cm/8009F830.c`](us/cm/8009F830.c) | round 10, lanes `cm-1` and `opus-cm` |
| `JOB/CM.X` | `0x800A03D8` | 199 | [`us/cm/800A03D8.c`](us/cm/800A03D8.c) | round 5, lane `small` |
| `JOB/CM.X` | `0x800A0D18` | 76 | [`us/cm/800A0D18.c`](us/cm/800A0D18.c) | round 5, lane `small` |
| `JOB/DM.X` | `0x800A1624` | 384 | [`us/dm/800A1624.c`](us/dm/800A1624.c) | round 4, lane `dm` |
| `JOB/DM.X` | `0x800A9128` | 22 | [`us/dm/800A9128.c`](us/dm/800A9128.c) | round 5, lane `small` |
| `JOB/SM.X` | `0x800ADF18` (`Tournament_Run`) | 374 | [`us/sm/800ADF18.c`](us/sm/800ADF18.c) | round 13, lane `tn-3` |
| `JOB/SM.X` | `0x800B5EDC` (`Forest_Run`) | 4 | [`us/sm/800B5EDC.c`](us/sm/800B5EDC.c) | round 11, lanes `fr-1` and `opus-fr` |
| `JOB/SM.X` | `0x800BC434` | 159 | [`us/sm/800BC434.c`](us/sm/800BC434.c) | round 3, lane `sm-a` |
| `JOB/SM.X` | `0x800C4228` | 79 | [`us/sm/800C4228.c`](us/sm/800C4228.c) | round 5, lane `sm-b` |
| `JOB/SM.X` | `0x800CAC94` | 175 | [`us/sm/800CAC94.c`](us/sm/800CAC94.c) | round 5, lane `sm-b` |
| `JOB/SM.X` | `0x800CCD78` | 7 | [`us/sm/800CCD78.c`](us/sm/800CCD78.c) | round 5, lane `sm-b` |
| `JOB/SM.X` | `0x800CFCA4` | 27 | [`us/sm/800CFCA4.c`](us/sm/800CFCA4.c) | pilot of 2026-12-21, then round 10, lane `opus-bio` |
| `JOB/SM.X` | `0x800D49EC` | 6 | [`us/sm/800D49EC.c`](us/sm/800D49EC.c) | round 11, lanes `d4-1` and `opus-d4` |
| `JOB/SM.X` | `0x800D6158` | 150 | [`us/sm/800D6158.c`](us/sm/800D6158.c) | round 5, lane `sm-c` |
| `JOB/SM.X` | `0x800D9344` | 8 | [`us/sm/800D9344.c`](us/sm/800D9344.c) | round 5, lane `sm-c` |
| `JOB/SM.X` | `0x800D9680` (`MuscleGame_Init`) | 64 | [`us/sm/800D9680.c`](us/sm/800D9680.c) | round 5, lane `sm-c`; round 13, lane `mg-1` |
| `JOB/TM.X` | `0x800A20F8` | 35 | [`us/tm/800A20F8.c`](us/tm/800A20F8.c) | round 10, lanes `tm-3` and `opus-tm` |
| `JOB/VS.X` | `0x8009FCE0` | 6,260, with all 27 effect blocks written (2,660 with `--loose`) | [`us/vs/8009FCE0.c`](us/vs/8009FCE0.c) | round 8, lane `vs`; pilot of 2026-12-21; round 13, 22 block lanes and a merge lane |
| `JOB/VS.X` | `0x800B1B58` | 49 | [`us/vs/800B1B58.c`](us/vs/800B1B58.c) | round 12, lanes `vb-3` and `opus-vb` |
| `JOB/VS.X` | `0x800B278C` | 177 | [`us/vs/800B278C.c`](us/vs/800B278C.c) | round 5, lane `vs-a` |
| `JOB/VS.X` | `0x800B31A0` | 377 | [`us/vs/800B31A0.c`](us/vs/800B31A0.c) | round 11, lanes `vr-2` and `opus-vr` |
| `JOB/VS.X` | `0x800B4364` | 93 | [`us/vs/800B4364.c`](us/vs/800B4364.c) | round 12, lanes `vf-1` and `opus-vf` |
| `JOB/VS.X` | `0x800B7264` | 293 | [`us/vs/800B7264.c`](us/vs/800B7264.c) | round 5, lane `vs-a` |
| `JOB/VS.X` | `0x800B98B4` | 173 | [`us/vs/800B98B4.c`](us/vs/800B98B4.c) | round 5, lane `vs-b` |
| `JOB/VS.X` | `0x800B9F70` | 14 | [`us/vs/800B9F70.c`](us/vs/800B9F70.c) | round 5, lane `vs-b` |
| `JOB/VS.X` | `0x800BAF20` | 315 | [`us/vs/800BAF20.c`](us/vs/800BAF20.c) | round 5, lane `vs-b` |
| `JOB/VS.X` | `0x800BC248` | 10 | [`us/vs/800BC248.c`](us/vs/800BC248.c) | round 11, lanes `vd-3` and `opus-vd`; round 12, lane `cause-vd` |
| `JOB/VS.X` | `0x800C0508` | 175 | [`us/vs/800C0508.c`](us/vs/800C0508.c) | round 5, lane `vs-b` |
| `JOB/VS.X` | `0x800C1594` | 4 | [`us/vs/800C1594.c`](us/vs/800C1594.c) | round 11, lanes `vh-2` and `opus-vh` |
| `JOB/VS.X` | `0x800C3608` | 50 | [`us/vs/800C3608.c`](us/vs/800C3608.c) | round 5, lane `vs-b` |

## JP drafts

Each file holds a JP body for a US function that matches. The JP twin does
not match yet ([`docs/matching.md`](../docs/matching.md), "Porting to
JP"). "Differences" is the count from this command on 2026-12-20, with
the JP address of the row:

```
python3 tools/match/try.py drafts/jp/sm/800CD6C4.c --version jp --aligned -q --func func_800CD6C4 --addr 800CAE80
```

The counts of TM `0x800A35E8` and VM `0x800A5FB4` are much higher than
the counts in `docs/matching.md` (12 differences and 11 groups). The
cause is one swap of two saved registers, which changes almost every row
([`notes/r7-jp.md`](notes/r7-jp.md)). The earlier lanes counted structure
only.

| Image | Function (US) | JP address | Differences | File | From |
|---|---|---|---|---|---|
| `JOB/TM.X` | `0x800A5B94` | `0x800A3D88` | 12 | [`jp/tm/800A5B94.c`](jp/tm/800A5B94.c) | round 3, lane `jp-tmvm` |
| `JOB/TM.X` | `0x800A35E8` | `0x800A190C` | 157 | [`jp/tm/800A35E8.c`](jp/tm/800A35E8.c) | round 4, lane `jp-dmtmvm` |
| `JOB/VM.X` | `0x800A5FB4` | `0x800A4584` | 171 | [`jp/vm/800A5FB4.c`](jp/vm/800A5FB4.c) | round 4, lane `jp-dmtmvm` |
| `JOB/SM.X` | `0x800CD6C4` | `0x800CAE80` | 3 | [`jp/sm/800CD6C4.c`](jp/sm/800CD6C4.c) | round 4, lane `jp-sm` |
| `JOB/SM.X` | `0x800B8EF0` (`Training_Run`) | `0x800B6C74` | 4 (from the wrapper script that the note names) | [`jp/sm/800B8EF0.c`](jp/sm/800B8EF0.c) | round 12, the JP lane (2026-12-21, [`notes/r12-jp.md`](notes/r12-jp.md)) |
| `JOB/VS.X` | `0x800C276C` | `0x800C0BA8` | 289 | [`jp/vs/800C276C.c`](jp/vs/800C276C.c) | round 10, the JP lane (2026-12-21, [`notes/r10-jp.md`](notes/r10-jp.md)) |

## Notes

[`notes/`](notes/) has the notes of each lane of rounds 5 to 9, as the
lane wrote them. [`notes/pilot-sonnet.md`](notes/pilot-sonnet.md) has the
results of the first-draft pilot of 2026-12-21.
[`notes/r10-round.md`](notes/r10-round.md) has the results of round 10,
and the `r10-` notes have the steps of each Opus lane of that round.
[`notes/r11-round.md`](notes/r11-round.md) and the `r11-` notes do the same for round 11, and
[`notes/r12-round.md`](notes/r12-round.md) and the `r12-` notes for round 12.
[`notes/r13-round.md`](notes/r13-round.md) has the results of round 13. Its `r13-` notes are the notes of the draft lanes, and `r13-vs-` are the notes of the block lanes of `JOB/VS.X` `0x8009FCE0`. A note can name a script or a file in a scratch folder
that is not in the repo. The tools in `tools/match/` replace those
scripts.
