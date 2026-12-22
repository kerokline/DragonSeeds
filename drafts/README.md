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
python3 tools/match/try.py drafts/us/vs/8009FCE0.c --aligned
```

Run it in WSL or Linux from the repo root, after `make`.

[`tools/match/README.md`](../tools/match/README.md) shows the other tools.
[`docs/matching.md`](../docs/matching.md) has the lessons and the open
blockers. The trace docs in [`docs/`](../docs/README.md) show what each
function does.

A draft can use a name that is older than the symbol files. Names from
the trace pass of 2026-12-20 are applied.

## US drafts

One US game function is open after round 14 (2026-12-21). The address is
US. "Differences" is the count from `tools/match/try.py --aligned -q`
with GCC 2.8.0, the US compiler since round 14.

| Image | Function | Differences | File | From |
|---|---|---|---|---|
| `JOB/VS.X` | `0x8009FCE0` | 1,281 of 12,386 instructions, with all 27 effect blocks written. The frame is `0x2F8`, and retail has `0x310`. Third pass: to complete | [`us/vs/8009FCE0.c`](us/vs/8009FCE0.c) | round 8, lane `vs`; pilot of 2026-12-21; round 13, 22 block lanes and a merge lane; round 14, lane `v0` ([`notes/r14-v0.md`](notes/r14-v0.md)) |

The whole-function count of this draft is not stable, because the
compare aligns 12,000 rows. `notes/r14-v0.md` describes a fixed-window
compare that gives a count for each block.

Round 14 matched the other 38 drafts that this table had. Each is in
`src/` now. [`notes/r14-round.md`](notes/r14-round.md) gives the start
count and the lane note of each one.

## JP drafts

Each file holds a JP body for a US function that matches. The JP twin does
not match yet ([`docs/matching.md`](../docs/matching.md), "Open JP ports
after round 14"). "Differences" is the count from this command, with the
JP address of the row:

```
python3 tools/match/try.py drafts/jp/vs/800C276C.c --version jp --aligned -q --func func_800C276C --addr 800C0BA8
```

| Image | Function (US) | JP address | Differences | File | From |
|---|---|---|---|---|---|
| `JOB/VS.X` | `0x800C276C` | `0x800C0BA8` | 33 (289 before round 14) | [`jp/vs/800C276C.c`](jp/vs/800C276C.c) | round 10, the JP lane; round 14, JP lane `vs` (2026-12-21, [`notes/r14-jp-vs.md`](notes/r14-jp-vs.md)) |

`JOB/SM.X` `Save_Run` (JP `0x800A68EC`) is also open on JP. It has no
draft: the JP screen is older and needs a body of its own.

Round 14 ported the other five drafts that this table had: TM
`0x800A5B94` and `0x800A35E8`, VM `0x800A5FB4`, SM `0x800CD6C4` and
`Training_Run`.

## Notes

[`notes/`](notes/) has the notes of each lane of rounds 5 to 9, as the
lane wrote them. [`notes/pilot-sonnet.md`](notes/pilot-sonnet.md) has the
results of the first-draft pilot of 2026-12-21.
[`notes/r10-round.md`](notes/r10-round.md) has the results of round 10,
and the `r10-` notes have the steps of each Opus lane of that round.
[`notes/r11-round.md`](notes/r11-round.md) and the `r11-` notes do the same for round 11, and
[`notes/r12-round.md`](notes/r12-round.md) and the `r12-` notes for round 12.
[`notes/r14-round.md`](notes/r14-round.md) has the results of round 14, and the `r14-` notes have the steps of each lane: `r14-x`, `-c`, `-d`, `-s` and `-v` for the second pass, `r14-jp-` for the JP lanes, and `r14-b` for the block lanes of `JOB/VS.X` `0x8009FCE0`.
[`notes/r13-round.md`](notes/r13-round.md) has the results of round 13. Its `r13-` notes are the notes of the draft lanes, and `r13-vs-` are the notes of the block lanes of `JOB/VS.X` `0x8009FCE0`. A note can name a script or a file in a scratch folder
that is not in the repo. The tools in `tools/match/` replace those
scripts.
