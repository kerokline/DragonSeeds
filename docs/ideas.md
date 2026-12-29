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
  first count can be the shared functions with declarations that disagree: 91 of 532
  (measured with `tools/native/spike.py`, 2026-12-26, [`HANDOFF.md`](HANDOFF.md)).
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
- **Depends on:** a decision to publish a release. The Windows build is there ([`windows-build.md`](windows-build.md)).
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

### Textures with the correct perspective

- **Idea:** the PS1 bends a texture on a large triangle, because it does not use the depth of
  the points. Keep the depth and draw the texture correctly, as an option.
- **Value:** not known. The floor of the arena is probably the best place to see it (**guess**).
- **Cost:** medium. The depth can go with the fractions of the points.
- **Depends on:** step A2 of [`picture-pilots.md`](picture-pilots.md).
- **Source:** the owner's question about a larger picture, 2026-12-27.
- **Look again:** after step A2.

### Draw the larger picture with the graphics card

- **Idea:** draw the second picture on the graphics card in place of the CPU.
- **Value:** higher scales, for example 4x and more.
- **Cost:** high. The mix modes and the copies in the VRAM must work there too.
- **Depends on:** the measured time of step A1 and the record of step D1 of
  [`picture-pilots.md`](picture-pilots.md). Its part "The graphics card" has the two levels.
- **Source:** the owner's question about a larger picture, 2026-12-27.
- **Look again:** if 2x is too slow on the CPU, or if the owner wants more than 2x.

### Evolved combat: a CPU that fights to its strengths

- **Idea:** a new rule, off by default, where the stats of a CPU dragon change its choices.
  - A dragon with more attack power comes near and uses physical attacks.
  - A dragon with more special power stays back, reflects, and uses specials.
  - A dragon with no ATTACKS left comes near for physical attacks.
- **Value:** the dragon of the opponent tells the player what to expect, so the player can
  plan. Now the choices come from the HP, the ATTACKS left, the range and a random
  personality, and not from the stats
  ([`battle-systems.md`](battle-systems.md), "The weights of mood 0"). The third part is in
  the game in a weak form. With no ATTACKS, the CPU comes nearer in 34% of its picks at the
  middle range and not 19%, and in 39% at the far range and not 24%. But at the far range it
  still reflects in 39%, and at the near range it moves back in 28% (measured, mood 0).
- **Cost:** medium (**guess**). The code is one step in `Ai_PickCommands`, behind a seam: it
  changes a copy of the row of weights before the random pick. The two powers go into the
  same damage formula ([`battle.md`](battle.md)), so the step can compare them directly. The
  balance is most of the work.
- **Depends on:** three decisions of the owner. Does the rule also change the answers of moods
  1 and 2? Does the random personality stay, as a small difference between dragons? Which
  battles use the rule? It also needs an entry in [`DIVERGENCE.md`](DIVERGENCE.md). With the
  rule off, the number of `rand` calls and the picks must stay the same.
- **Source:** the owner, 2026-12-29.
- **Look again:** when the owner wants new rules for the battles. A first step can be the
  third part only, because it changes the least.
