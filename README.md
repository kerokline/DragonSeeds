# The `wiki` branch

This branch is the source of the project wiki, published by GitHub Pages at
<https://kerokline.github.io/DragonSeeds/>. It shares no history with `main`.

- Each page is a Markdown file with a short front-matter block (`title`,
  `nav_order`). The theme is [Just the Docs](https://just-the-docs.com/).
- Edit on GitHub with the "Edit this page" link, or locally in a worktree:
  `git worktree add ../DragonSeeds-wiki wiki`.
- Pull requests go to `wiki`, not `main`. Commits need a DCO sign-off
  (`git commit -s`), as on `main`.
- The site rebuilds about a minute after a push to `wiki`.

Rules: the same as `main` (`CLAUDE.md` there). Never put game data on a
page: no text dumps, no extracted pictures. A fact about the game is not
game data: a page can give a full list or a full rule that states facts
about the game. A page summarizes a finding from `docs/` on `main` and
links to it.
