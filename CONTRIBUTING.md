# Contributing

Thank you for helping. This page tells you what a pull request needs.

## Sign every commit (DCO)

Every non-merge commit needs a `Signed-off-by:` line with your real name and
email. `git commit -s` adds it. CI checks every pull request
(`.github/workflows/dco.yml`).

The line says that you agree to the
[Developer Certificate of Origin 1.1](https://developercertificate.org/): you
wrote the change, or you have the right to submit it under this project's
license. It is the project's record of where each contribution came from.
For a decompilation that record matters more than usual, because it keeps
"a contributor wrote this C" separate from "this was copied from somewhere".

Turn on the repo's hooks once per clone. They check the sign-off and the
game-data rule below before each commit, so CI has nothing to catch:

```sh
git config core.hooksPath .githooks
```

The same setting turns on the `post-merge` hook. After you pull `main`, it
runs `tools/publish-status.sh`. That script runs `make`, and if the build
matches, it updates the wiki's Status page. It needs WSL or Linux and a wiki
worktree (`git worktree add ../DragonSeeds-wiki wiki`). To turn it off, run
`git config dragonseeds.publishStatus false`.

To fix a branch that is missing sign-offs:

```sh
git rebase --signoff main
git push --force-with-lease
```

## Never commit game data

Never commit a disc image, a file extracted from a disc, or a dump of
memory, even a small one. Also never paste one into an issue, a comment
or a commit message. Names, sizes, addresses and hashes are fine. Contents
are not.

The assembly and data files that `splat` writes (`asm/`, `assets/`) come
from the retail exe, so they are game data too. The build regenerates them
from your own disc. Commit the C, the headers and the splat config, never
what splat writes.

`.gitignore` covers the usual files. `tools/check-game-data.sh` rejects
each binary file, splat output, the generated data files, and text that
holds a dump. An image in `docs/images/` is the one binary file that it
accepts. The pre-commit hook checks the staged files. CI checks each commit,
so a later commit that removes the file does not help. The check cannot find
each paste, so a paste is up to you.

If the check rejects a table that is not from the game, add the file and its
number of lines to `KNOWN_TABLES` in `tools/check_game_data.py`. Say where
the table comes from.

## Evidence

A claim about the game's code cites the measurement that produced it: the
command you ran, the address, the disc. "I remember that..." is not
evidence. [`docs/README.md`](docs/README.md) says where notes go and how to
mark them.

## Pull requests

Every change to `main` lands through a pull request. Nobody pushes to
`main` directly. Changes to the `wiki` branch are committed directly.

- Work on a topic branch, named `<area>/<short-topic>` (for example
  `docs/overlay-loader`).
- One topic for each pull request.
- CI must pass before a merge.
- Say which disc (US or JP) you measured against.
- Use clear commit subjects in the imperative, for example
  `disc: list the JOB overlays`.
