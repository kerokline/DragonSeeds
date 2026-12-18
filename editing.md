---
title: Editing this wiki
nav_order: 99
---

# Editing this wiki

This wiki is a website built from the
[`wiki` branch](https://github.com/kerokline/DragonSeeds/tree/wiki) of the
project repository. Each page is a Markdown file.

- **Small fix:** use the "Edit this page on GitHub" link at the bottom of a
  page. GitHub opens a pull request to the `wiki` branch.
- **Larger change:** clone the repository, then
  `git worktree add ../DragonSeeds-wiki wiki`, edit, and open a pull request
  to `wiki`.
- **Every commit needs a DCO sign-off** (`git commit -s`).
- **New page:** add a Markdown file with front matter:

  ```yaml
  ---
  title: Page title
  nav_order: 3
  ---
  ```

## Rules

- No game data: no text dumps, no extracted pictures or sounds, no hex
  dumps longer than a few bytes. Names, sizes, addresses and hashes are fine.
- A page about the game's code summarizes a finding from `docs/` on the
  `main` branch and links to it, so that the evidence stays with the code.
