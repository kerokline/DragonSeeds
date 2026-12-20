# Where notes go

| File | Holds |
|---|---|
| [`STATUS.md`](STATUS.md) | What is true today. One table. |
| [`HANDOFF.md`](HANDOFF.md) | What to do next, and traps. |
| [`PLAN.md`](PLAN.md) | What we intend, and why. |
| [`breeding.md`](breeding.md) | How the species, the phrase and the name become the values of a new dragon. |
| [`discs.md`](discs.md) | The retail discs: hashes, layout, US/JP differences. |
| [`exe-files.md`](exe-files.md) | The source-file edges in the US exe, and how they were found. |
| [`names.md`](names.md) | How to name a function or an object, and the evidence for each name. |
| [`overlays.md`](overlays.md) | The seven `JOB/*.X` code overlays: load base, loader, layout. |
| [`text.md`](text.md) | The glyph-code text tables, the US code map, and the functions that use each table. |
| [`toolchain.md`](toolchain.md) | The compiler, flags and SDK that built the game, and how that was measured. |
| [`matching.md`](matching.md) | How to match a function, our lessons and traps, and where Frost's BoF3 lessons apply. |
| [`refactor-targets.md`](refactor-targets.md) | Places where the matching C has a form that only steers the compiler. Each one is a place to look again. |
| `<topic>.md` | A finding: one subject for each file, lowercase with hyphens (`overlay-loader.md`). |

The `wiki` branch (published at <https://kerokline.github.io/DragonSeeds/>)
holds reader-facing reference pages. A finding goes into `docs/` first,
with its evidence. A wiki page summarizes it and links back.

## Status headers

Each finding starts with one line that says how sure it is:

- **measured**: a tool or a disassembly produced it. Give the command.
- **inferred**: it follows from measured facts. Name them.
- **guess**: not checked yet. Say what would check it.

## The evidence rule

A claim about the game's code cites the measurement that produced it: the
disc (US or JP), the file, the address, and the command. A claim without one
is a guess and is marked as one. This includes facts that "everyone knows"
about the game.

## Never in a doc

The contents of a game file: no hex dumps longer than a few bytes to
identify a format, no text tables, no extracted pictures. Names, sizes,
offsets, addresses and hashes are fine.
