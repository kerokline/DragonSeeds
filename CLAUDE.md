# Dragon Seeds decomp: session bootstrap

A matching decompilation of Jaleco's 1998 PlayStation game *Dragon Seeds*
(US `SLUS_007.34` first, then JP `SLPS_015.14`), and later a native build
with our own executable and launcher made from the same C.

**Read at session start:**

1. This file.
2. [`docs/STATUS.md`](docs/STATUS.md), for what is true today, and
   [`docs/HANDOFF.md`](docs/HANDOFF.md), for what to pick up next.
3. [`docs/PLAN.md`](docs/PLAN.md), for the phases and the reasons.
4. [`docs/discs.md`](docs/discs.md), for the discs and how they differ.
5. [`docs/README.md`](docs/README.md), for where notes go.

Status is not restated here. `STATUS.md` is authoritative.

## Hard rules

1. **Never commit game data.** No disc images, no files extracted from a
   disc, no memory dumps. Also never paste one into a doc, an issue or a
   commit message. Discs live in the ignored `inputs/discs/`, and extractions
   go to `build/` or a scratch folder. splat output (`asm/`, `assets/`) is
   made from the retail exe, so it is game data too: the build regenerates
   it, and git never holds it. Names, sizes, addresses and hashes are fine.
   Contents are not. On the wiki, a fact about the game is not game data:
   a page can give a full list or a full rule that states facts about the
   game, in our own words (wiki `editing.md`). The disc's code and tables
   stay out. `tools/check-game-data.sh` enforces this in CI and in
   the pre-commit hook (`git config core.hooksPath .githooks`).
2. **The matching C is the record.** A change that makes a function stop
   matching is a bug, whatever it improves. Changes for the native build go
   behind seams (PLAN section 4), and every change in behavior gets a
   `docs/DIVERGENCE.md` entry.
3. **Addresses are load-bearing.** `0x8002BBD0` is a place in a specific
   exe. Never reformat or "clean up" one without knowing what it points at,
   and always say which disc it belongs to.
4. **No stubs.** A function that replaces original code is complete, or
   it aborts loudly. `return 0;` or `// TODO` in its place is a silent fork.
5. **Evidence over assertion.** A claim about the game cites the measurement
   that produced it (`docs/README.md`). Game facts that come from memory are
   guesses. Mark them as guesses, or ask the owner.
6. **Every commit is signed off.** Use `git commit -s`. CI checks every pull
   request. Never rewrite history to add a missing sign-off without asking
   the owner first.
7. **Vendor nothing copyleft.** The project is MIT. Read other decomps and
   cite them, but do not copy their code.
8. **Text that people read outside the game is in ASD-STE100 Simplified
   Technical English.** This covers every README, the wiki, `CONTRIBUTING.md`,
   issue and pull-request templates, and all launcher and native-build UI:
   labels, dialogs, messages and errors.
   - Short sentences: 20 words at most in an instruction, 25 in a
     description. One topic for each sentence, and six sentences at most in
     a paragraph.
   - Active voice. Instructions in the imperative ("Put your disc in
     `inputs/discs/`").
   - One word for one meaning. Use the same term each time, and do not
     change words for variety.
   - A label says what its control does ("Check disc", not "OK").
   - **Never the game's own text.** Dialogue, menus, item and place names
     and their translations keep their own voice. This rule does not
     rewrite them.

## Branches

| Branch | Holds | How changes land |
|---|---|---|
| `main` | Source, tools, `docs/`. | Pull request only. |
| `wiki` | The wiki: a Jekyll site that GitHub Pages builds. No shared history with `main`. Edit it in a worktree: `git worktree add ../DragonSeeds-wiki wiki`. | Commit directly to `wiki`. |

A change to `main` goes through a pull request:

1. Make a topic branch from an up-to-date `main`. Name it
   `<area>/<short-topic>`, for example `split/first-config` or
   `docs/overlay-loader`.
2. Commit with `git commit -s`, and push the branch.
3. Open a pull request against `main`. Say which disc (US or JP) any
   measurement used (`CONTRIBUTING.md`).
4. Merge only when CI passes and the owner approves. Never push to `main`
   directly. Never merge a pull request without the owner's approval.

## Environment

Machine-specific notes (interpreter names, toolchains, where the discs are)
go in `CLAUDE.local.md` in the repo root. Git does not track that file.
