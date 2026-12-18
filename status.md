---
title: Status
nav_order: 2
---

# Status

How much of the game is decompiled, and where each phase of the project is.
[`docs/STATUS.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/STATUS.md)
on the `main` branch is the authoritative state. This page summarizes it.

## Matching progress

A function is **matched** when its C compiles to the retail bytes. The
build checks each whole image against its retail SHA-1, so a matched
function is proved, not estimated.

Both discs build from one source tree. The Japanese disc uses the same C
files, with `VERSION_JP` conditionals where its code differs. Its game
code was built with a different compiler, Cygnus GCC 2.7.2, and the
Japanese build uses that compiler too.

{% assign keys = "progress,progress_jp" | split: "," %}
{%- for key in keys %}
{%- assign p = site.data[key] %}
{%- if p == nil %}{% continue %}{% endif %}
{%- if p.version == "jp" %}{% assign disc = "Japanese disc (SLPS_015.14)" %}{% else %}{% assign disc = "North American disc (SLUS_007.34)" %}{% endif %}

### {{ disc }}

*Measured on {{ p.updated }} from commit
[`{{ p.commit }}`](https://github.com/kerokline/DragonSeeds/commit/{{ p.commit }}).*

| Image | Part | Functions matched | Bytes matched | Progress |
|---|---|---|---|---|
{%- assign gf = 0 %}{% assign gfm = 0 %}{% assign gb = 0 %}{% assign gbm = 0 %}
{%- for image in p.images %}
{%- for part in image %}{% if part[0] == "name" %}{% continue %}{% endif %}
{%- assign d = part[1] %}
{%- if part[0] == "game" %}{% assign label = "Game code" %}{% assign gf = gf | plus: d.functions %}{% assign gfm = gfm | plus: d.functions_matched %}{% assign gb = gb | plus: d.bytes %}{% assign gbm = gbm | plus: d.bytes_matched %}{% else %}{% assign label = "PsyQ SDK library" %}{% endif %}
{%- assign pct = d.bytes_matched | times: 100.0 | divided_by: d.bytes %}
| {{ image.name }} | {{ label }} | {{ d.functions_matched }} of {{ d.functions }} | {{ d.bytes_matched }} of {{ d.bytes }} | <span class="ds-bar"><span style="width: {{ pct | round: 2 }}%"></span></span> {{ pct | round: 2 }}% |
{%- endfor %}
{%- endfor %}
{%- assign gpct = gbm | times: 100.0 | divided_by: gb %}
| **All images** | **Game code** | **{{ gfm }} of {{ gf }}** | **{{ gbm }} of {{ gb }}** | <span class="ds-bar"><span style="width: {{ gpct | round: 2 }}%"></span></span> **{{ gpct | round: 2 }}%** |
{% endfor %}

The **game code** is the code that Jaleco wrote. Most of it is in the
seven `JOB/*.X` overlays ([The JOB overlays](overlays.html)). The **PsyQ
SDK library** is Sony's library code, linked into the exe. It is counted
apart, because the project does not decompile the SDK as game source.

## Phases

| Phase | State | Now |
|---|---|---|
{%- for phase in site.data.phases.phases %}
| {{ phase.name }} | <span class="ds-state ds-state-{{ phase.state | replace: " ", "-" }}">{{ phase.state }}</span> | {{ phase.note }} |
{%- endfor %}

*Phases updated {{ site.data.phases.updated }}.
[`docs/PLAN.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/PLAN.md)
gives the reasons for each phase.*

## Update this page

The progress updates itself. After you pull `main`, the `post-merge` hook
runs `tools/publish-status.sh`. That script builds both discs. If both
builds match, it commits the new counts to `_data/progress.yml` (North
American disc) and `_data/progress_jp.yml` (Japanese disc) here, and pushes
them. The hook needs `git config core.hooksPath .githooks` and this wiki
worktree.

To update the progress by hand, run `bash tools/publish-status.sh` on `main`.

The phases do not update themselves. When `docs/STATUS.md` changes, edit
`_data/phases.yml` and commit it with `git commit -s`.
