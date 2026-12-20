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
- A fact about the game is not game data. A page can give a full list or
  a full rule when each line states a fact about the game. For example,
  a page can list the names that change the growth rates.
- Write a list or a rule in your own words. Do not copy code from the
  disc, and do not copy a table as its bytes.
- A page about the game's code summarizes a finding from `docs/` on the
  `main` branch and links to it, so that the evidence stays with the code.
