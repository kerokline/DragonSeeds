---
title: Status
nav_order: 2
---

# Status

How much of the game is decompiled, and where each phase of the project is.
[`docs/STATUS.md`](https://github.com/kerokline/DragonSeeds/blob/main/docs/STATUS.md)
on the `main` branch is the authoritative state. This page summarizes it.

{% assign p = site.data.progress %}

## Matching progress

A function is **matched** when its C compiles to the retail bytes. The
build checks the whole image against the retail SHA-1, so a matched
function is proved, not estimated.

*Measured on {{ p.updated }} from commit
[`{{ p.commit }}`](https://github.com/kerokline/DragonSeeds/commit/{{ p.commit }}),
on the North American disc.*

{% for image in p.images %}
### {{ image.name }}

| Part | Functions matched | Bytes matched | Progress |
|---|---|---|---|
{%- for part in image %}{% if part[0] == "name" %}{% continue %}{% endif %}
{%- assign d = part[1] %}
{%- assign pct = d.bytes_matched | times: 100.0 | divided_by: d.bytes %}
{%- if part[0] == "game" %}{% assign label = "Game code" %}{% else %}{% assign label = "PsyQ SDK library" %}{% endif %}
| {{ label }} | {{ d.functions_matched }} of {{ d.functions }} | {{ d.bytes_matched }} of {{ d.bytes }} | <span class="ds-bar"><span style="width: {{ pct | round: 2 }}%"></span></span> {{ pct | round: 2 }}% |
{%- endfor %}
{% endfor %}

The **game code** is the code that Jaleco wrote. The **PsyQ SDK library**
is Sony's library code, linked into the exe. It is counted apart, because
the project does not decompile the SDK as game source.

The seven `JOB/*.X` overlays hold most of the game's code. They are not
split yet, so they are not counted here. See
[The JOB overlays](overlays.html).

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
runs `tools/publish-status.sh`. That script runs `make`. If the build
matches, it commits the new counts to `_data/progress.yml` here and pushes
them. The hook needs `git config core.hooksPath .githooks` and this wiki
worktree.

To update the progress by hand, run `bash tools/publish-status.sh` on `main`.

The phases do not update themselves. When `docs/STATUS.md` changes, edit
`_data/phases.yml` and commit it with `git commit -s`.
