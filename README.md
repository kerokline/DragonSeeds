# Dragon Seeds decomp

A decompilation and preservation project for Jaleco's 1998 PlayStation game
*Dragon Seeds* (*Dragon Seeds: Saishū Shinka Keitai* in Japan).

The goal is in two parts:

1. **A matching decompilation**: readable C that compiles to the retail
   machine code, byte for byte. This is the archival record of what the game
   *was*.
2. **A native build**: the same C, built for modern PCs with our own
   executable and launcher. The game never had a PC release, so this repo
   builds one from the decompiled source.

Fan project. It is not affiliated with or endorsed by the rights holders of
*Dragon Seeds*. **No game data is included. Bring your own disc.**

## Status

Each game function of the two retail discs (North American and Japanese)
builds byte for byte from C. The library code of both discs is not C. The
native build runs the game in a window, with picture, sound and input. There
is no release for players yet. [`docs/STATUS.md`](docs/STATUS.md) is the
authoritative state, and [`docs/HANDOFF.md`](docs/HANDOFF.md) says what comes
next.

## Your disc

Put your dumps in `inputs/discs/` in the repo root. Git ignores the folder.
Redump-style `.cue`/`.bin` dumps work directly. Convert a `.chd` with
`chdman extractcd -i game.chd -o game.cue` first.
[`docs/discs.md`](docs/discs.md) lists the dumps this project is verified
against.

```sh
python tools/disc.py ls      "inputs/discs/Dragon Seeds (USA).cue"
python tools/disc.py compare "inputs/discs/Dragon Seeds (USA).cue" \
                             "inputs/discs/Dragon Seeds - Saishuu Shinka Keitai (Japan).cue"
```

The build makes its assembly and data files from your own exe. They are
game data, so git ignores them, and they never appear in a commit.

## Build

Build in WSL or Linux on x86-64. You need `make`, `curl`, `unzip`, `patch` and
`python3`. The setup script gets all other tools at fixed versions.

```sh
sh tools/setup.sh   # get the pinned tools, once
make extract        # copy the boot exe from your disc
make                # build the US exe and its seven overlays, and check each SHA-1
make VERSION=jp     # do the same for the Japanese disc
```

A correct build prints `OK` for each of the eight images of a disc.
[`docs/toolchain.md`](docs/toolchain.md) lists the tools and their versions.

To build the native program on Windows, read
[`docs/windows-build.md`](docs/windows-build.md).

## Documentation

- [`docs/PLAN.md`](docs/PLAN.md): what we intend and why.
- [`docs/discs.md`](docs/discs.md): the two retail discs and how they differ.
- [`docs/README.md`](docs/README.md): where notes go.
- **The wiki** is a website built from this repo's
  [`wiki`](https://github.com/kerokline/DragonSeeds/tree/wiki) branch:
  <https://kerokline.github.io/DragonSeeds/>. It holds reader-facing
  reference pages. `docs/` holds the working notes.

## Contributing

Read [`CONTRIBUTING.md`](CONTRIBUTING.md). Every commit needs a DCO
sign-off (`git commit -s`).

## License

[MIT](LICENSE) for code and docs that contributors write, to the extent they
own the rights. *Dragon Seeds* and its code, data and marks belong to their
rights holders, and this project claims no rights over them. See
[`NOTICE`](NOTICE).
