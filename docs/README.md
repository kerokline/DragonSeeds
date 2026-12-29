# Where notes go

| File | Holds |
|---|---|
| [`STATUS.md`](STATUS.md) | What is true today. One table. |
| [`HANDOFF.md`](HANDOFF.md) | What to do next, and traps. |
| [`PLAN.md`](PLAN.md) | What we intend, and why. |
| [`ideas.md`](ideas.md) | Ideas that nobody decided or scheduled. `HANDOFF.md` has the next work, and `PLAN.md` has the phases that we intend. An idea moves to one of them when the owner decides it. |
| [`DIVERGENCE.md`](DIVERGENCE.md) | Each place where the native build does not do what the retail game does. |
| [`battle-files.md`](battle-files.md) | The files of `CD/`: the models, the motions, the effects, and the catalog tool. |
| [`dt-files.md`](dt-files.md) | The files of `DT/`: the archive format, the font, and the pictures that differ between the discs. |
| [`breeding.md`](breeding.md) | How the species, the phrase and the name become the values of a new dragon. |
| [`discs.md`](discs.md) | The retail discs: hashes, layout, US/JP differences. |
| [`regions.md`](regions.md) | What the JP game and the US game do differently: play, pause, buttons, text, saves and numbers. |
| [`shared-names.md`](shared-names.md) | The design for one set of dragon names with an effect, for the two discs. |
| [`exe-files.md`](exe-files.md) | The source-file edges in the US exe, and how they were found. |
| [`names.md`](names.md) | How to name a function or an object, and the evidence for each name. |
| [`names-exe.md`](names-exe.md) | The names of the exe pass, with the addresses and the evidence, and the exe objects that keep the splat name. |
| [`names-sm-cm.md`](names-sm-cm.md) | The names of the CM and SM pass, with the addresses and the evidence. |
| [`names-vm-tm-o1.md`](names-vm-tm-o1.md) | The names of the VM, TM and O1 pass, with the addresses and the evidence. |
| [`overlays.md`](overlays.md) | The seven `JOB/*.X` code overlays: load base, loader, layout. |
| [`text.md`](text.md) | The glyph-code text tables, the US and JP code maps, and the functions that use each table. |
| [`sdk.md`](sdk.md) | The PsyQ library in the boot exe: objects, names, and the functions that the game calls. |
| [`native-spike.md`](native-spike.md) | The compile spike for the native build: what fails for x86-64 and what a link needs. |
| [`native-data.md`](native-data.md) | How the game data moves from asm to C: definitions in git, values from the disc. The pilot on `JOB/O1.X`. |
| [`launcher.md`](launcher.md) | The launcher: its decisions, its pages, the settings file and its check. |
| [`windows-build.md`](windows-build.md) | The native build on Windows: the tools, the `.zip` file for players, and its checks. |
| [`native-plan.md`](native-plan.md) | The plan for the first native program: the milestones of step 3, the check of each one, and the open decisions. |
| [`data-map.md`](data-map.md) | The inventory of all data objects on both discs: size, owner, type, address words. |
| [`text-codec.md`](text-codec.md) | The codec that changes glyph codes to text and back with no loss, and its proof on both discs. |
| [`disc-runner.md`](disc-runner.md) | The build of both discs on the owner's self-hosted runner: the script, the risks and the setup. |
| [`toolchain.md`](toolchain.md) | The compiler, flags and SDK that built the game, and how that was measured. |
| [`matching.md`](matching.md) | How to match a function, our lessons and traps, and where Frost's BoF3 lessons apply. |
| [`refactor-targets.md`](refactor-targets.md) | Places where the matching C has a form that only steers the compiler. Each one is a place to look again. |
| [`modes.md`](modes.md) | The game modes, the overlay that each one loads, and four exe functions. |
| [`game-start.md`](game-start.md) | `JOB/DM.X`: the load screen and the first scenes of a new game. |
| [`town.md`](town.md) | The town map, the home scenes and the records screen. |
| [`panels.md`](panels.md) | The shared panels and helpers of `JOB/SM.X`, and fields of the save block. |
| [`training.md`](training.md) | The Training Center and its two minigames. |
| [`tournament.md`](tournament.md) | The tournament: divisions, ranks, opponents, prizes. |
| [`wager.md`](wager.md) | The wager-battle place. |
| [`forest.md`](forest.md) | The forest: wild dragons from the memory card, and release. |
| [`biobank.md`](biobank.md) | The Biobank: the 16 cells of dragon storage. |
| [`save.md`](save.md) | The save scene, the card file and its checksum. |
| [`battle.md`](battle.md) | The battle in `JOB/VS.X`: the frame, the fighter values, the turn and damage rules. |
| [`battle-systems.md`](battle-systems.md) | The battle phases, the commands, the CPU, the camera and loading. |
| [`evolved-combat.md`](evolved-combat.md) | A design, not built: the stats of a CPU dragon change its choices. |
| [`vs-split.md`](vs-split.md) | Proof that `JOB/VS.X` `0x8009FCE0` is one function, and its 27 effect blocks. |
| [`two-player.md`](two-player.md) | `JOB/CM.X`, `JOB/TM.X` and `JOB/VM.X`: team battle, trade and wager battle. |
| [`widescreen.md`](widescreen.md) | The wide picture of the native build: the sizes, how it works, and its check. |
| [`frame-rate.md`](frame-rate.md) | The frame rate of the game, and what to check before a change to the picture. |
| [`smooth-catalog.md`](smooth-catalog.md) | The checklist of the parts outside the battles that moved 30 times a second, and what is left. |
| [`performance.md`](performance.md) | The time of the pictures: the tool, the numbers for 22 US runs, and the screen sync (VSync, Mailbox, Immediate). |
| [`double-speed.md`](double-speed.md) | The double speed of the native build (F1): how the sound keeps its speed, and the evidence. |
| [`picture-pilots.md`](picture-pilots.md) | Pilot plans, not built: models at 2x, slides at 60 pictures a second, and a frame record for a separate renderer. |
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
