# Ideas

Ideas that are not decided and not scheduled. The owner looks at them later.

- [`HANDOFF.md`](HANDOFF.md) has the next work, in order.
- [`PLAN.md`](PLAN.md) has the phases that we intend, and the reasons.
- This file has all other ideas. Nobody works on an entry before the owner decides it.

When the owner decides an idea, move it to `HANDOFF.md` or `PLAN.md`. When the owner
rejects it, delete it and give the reason in the commit message.

Each entry has the same six fields. A cost or a value is a **guess** if the entry does not
say "measured".

## CI

These entries come from a review of the workflows of the owner's *Breath of Fire III* PC
port, 2026-12-25. The first two ideas of that review are done: the workflow `native`,
and the self-test of the text codec in `checks`.

### Native tests with clang and its sanitizers

- **Idea:** run `tools/native-tests.sh` a second time, with clang and with the address and
  undefined-behavior checks.
- **Value:** high. The sanitizers found three wrong places in the game C before
  ([`native-plan.md`](native-plan.md)).
- **Cost:** low. One more job. The tests are slower with the checks.
- **Depends on:** the workflow `native`. The script must take the compiler flags.
- **Source:** CI review, 2026-12-25.
- **Look again:** when the workflow `native` ran for some pull requests with no false
  failure.

### Native build on Windows

- **Idea:** build the native program with clang on a Windows runner, and run the tests that
  need no disc.
- **Value:** high. Most players use Windows. Some tests are for Windows only.
- **Cost:** medium. `tools/setup.sh` is for Linux only, so json-c and SDL3 need a build
  step for Windows with the same pins and hashes.
- **Depends on:** the workflow `native`.
- **Source:** CI review, 2026-12-25.
- **Look again:** before the first release for players, or when a change breaks the build
  on Windows only.

### Stop old runs of `checks`

- **Idea:** a new push to a pull request stops the run of `checks` for the old push. The
  workflow `native` does this now.
- **Value:** low. A run of `checks` takes 16 to 30 seconds (measured, the 8 newest runs of
  2026-12-25).
- **Cost:** very low. Four lines.
- **Depends on:** nothing.
- **Source:** CI review, 2026-12-25.
- **Look again:** when `checks` takes more than about two minutes.

### Counts that must not increase

- **Idea:** keep a count of known problems in git. CI fails if the count increases. The
  first count can be the shared functions with declarations that disagree: 108 of 555
  (measured with `tools/native/spike.py`, 2026-12-24, [`HANDOFF.md`](HANDOFF.md)).
- **Value:** medium. A new problem cannot come in with no notice.
- **Cost:** medium. The tool needs a mode that compares with a file. Each correction must
  also change that file.
- **Depends on:** a tool that needs no disc and gives the same count on each machine.
- **Source:** CI review, 2026-12-25.
- **Look again:** when somebody starts to correct these declarations.

### Native build for macOS and ARM Linux

- **Idea:** build and test the native program on these systems too.
- **Value:** low now.
- **Cost:** high. The native build is for x86-64 today. In the BoF3 port, some macOS jobs
  got no runner and failed after 15 minutes (measured from its runs; the cause is inferred).
- **Depends on:** a decision to support these systems.
- **Source:** CI review, 2026-12-25.
- **Look again:** when a player asks for one of these systems.

### Release builds with an attestation

- **Idea:** a tag starts a workflow that builds the program for players. GitHub signs a
  statement that this repo built the file from this commit.
- **Value:** medium, and only when there is a release. A player can check the origin of
  the file.
- **Cost:** medium. The job needs more permissions than read. The files must hold no
  game data.
- **Depends on:** the Windows build, and a decision to publish a release.
- **Source:** CI review, 2026-12-25.
- **Look again:** when the owner plans the first release.

## Game

### New pictures for the words in the `DT/` pictures

- **Idea:** some words of the game are part of a picture in the `DT/` files, not text.
  Draw new pictures for these words.
- **Value:** the words in the pictures can then change like the text.
- **Cost:** not measured. Somebody must draw each picture for each language.
- **Depends on:** a list of the pictures that hold words, and a method to replace a picture
  with no game data in git.
- **Source:** **on hold (owner, 2026-12-25).** Each disc has its own pictures, tied to its
  localization. That works for the two languages.
- **Look again:** when something new must be drawn, or when we add a language.
