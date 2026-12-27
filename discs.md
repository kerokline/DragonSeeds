---
title: The retail discs
nav_order: 3
---

# The retail discs

*Summary of [`docs/discs.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/discs.md),
measured 2026-12-18 to 2026-12-26. That file has the method and the full numbers.*

| | North America | Japan |
|---|---|---|
| Boot executable | `SLUS_007.34` | `SLPS_015.14` |
| Dump (Redump name) | `Dragon Seeds (USA)` | `Dragon Seeds - Saishuu Shinka Keitai (Japan)` |
| `.bin` SHA-1 | `227f9922f3aa78dde0b89c7a1e47910f1879616a` | `9bc6191d8fc844188626077188ccb17560113d5b` |
| Tracks | 1 data track | 1 data track |

Check your dump against the SHA-1 above. A different hash means a
different dump or revision, and the project's numbers may not apply to it.

## How close are the two releases?

- **288 of 315 files are byte-identical.** 97 % of the bytes of the files
  that both discs have are the same.
- The files that differ are the boot executable, the seven `JOB/*.X` files,
  11 of the 26 `DT` files, two XA streams and one sound bank. This is
  what a localization changes.
- In the boot executable, **about three quarters of the functions are the
  same** once addresses are masked. The US executable file is 250 KB
  larger only because it stores its zero-filled BSS region. The content
  differs by about 7.3 KB.
- The seven `JOB/*.X` files are code overlays. See
  [The JOB overlays](overlays.html).

The two discs are one code base, and one decomp builds both. All 534
Japanese game functions build from the same C files as their North
American twins. Nine more game functions are on the North American disc
only.

## How the code differs

[How the two versions differ](versions.html) shows what the differences do
when you play.

These differences come from the functions that match on both discs.

- **Compiler:** the two discs were built with different compilers. See
  [Toolchain](toolchain.html).
- **Text:** a name is 6 glyphs long on the Japanese disc and 10 on the
  North American disc. Japanese glyphs are 12 to 16 pixels wide. Many
  screens position their text differently for this reason.
- **Buttons:** the menu code tests different button masks on the two
  discs.
- **Menus:** the table of menu handlers has 6 entries on the North
  American disc and 4 on the Japanese disc. Two North American handlers
  have no Japanese twin.
- **A few functions exist on one disc only.** In some places the Japanese
  code holds the body of a function that is separate on the North
  American disc.
- 211 files of the game source have a `VERSION_JP` conditional. The
  other files are the same for both discs.
- **Text codes:** the two discs use different codes for their glyphs. On
  the Japanese disc, the digits, the capital letters and the small letters
  are three runs of codes in order. Hiragana is one run in the order of
  Unicode, and katakana is two runs. The other codes are marks and 994
  kanji. All of them are decoded since 2026-12-25. [`docs/text.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/text.md)
  has the code map.
