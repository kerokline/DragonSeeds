# The disc build on the owner's machine

Status: the script and the guard are **measured** (2026-12-25, US and JP, WSL).
The workflow has never run on a runner: no runner is registered yet.

CI on GitHub has no disc, so it cannot run `make`. The owner's machine holds the
discs. A self-hosted runner there builds both discs from `main`.

| Part | Does |
|---|---|
| `tools/disc-build.sh` | Builds US and JP. It fails unless all 8 images of each disc print `OK`. |
| `.github/workflows/disc-build.yml` | Runs the script on the runner. |
| `tools/runner-guard.sh` | Runs on the runner before each job. It refuses all jobs but the disc build of `main`. |

## Run the script by hand

Run it in WSL or Linux, from the repo root:

```sh
DS_DISCS="<folder with the discs>" bash tools/disc-build.sh
```

`DS_DISCS` is not necessary when the discs are in `inputs/discs/`. The names of
the `.cue` files are the names in [`discs.md`](discs.md).

The script prints only the check results and the error lines of `make`. The full
output can hold asm, which is game data. It stays in `build/disc-build-<disc>.log`.
In a workflow it also writes one error for each disc that fails, with the first bad
image. GitHub shows it on the page of the run.

## The risk, and the decisions

GitHub advises against a self-hosted runner for a public repo
([secure use](https://docs.github.com/en/actions/reference/security/secure-use)).
The danger is a pull request from a fork. **Our triggers do not stop it**: the
pull request can bring a new workflow file with `on: pull_request` and
`runs-on: self-hosted`. So there are four layers:

1. **Approval.** GitHub waits for the owner before it runs a workflow from
   any external contributor. This is a repository setting (step 1 below).
2. **The guard.** The runner itself refuses a job that is not the disc build of
   `main`. A workflow cannot change this.
3. **A separate WSL distribution** with no access to the Windows drives. A job
   that passes the first two layers finds only the discs and the tools.
4. **The workflow.** It has read permission only, no secrets, no artifact and no
   cache. Its one action is pinned to a commit.

| Decision | Reason |
|---|---|
| Triggers: a push to `main`, and a manual run | An outside person can start neither of them. A pull request must be merged first. |
| A push needs the repository variable `DISC_RUNNER` = `on` | With no runner, a job waits 24 hours and then fails. With the variable off, GitHub skips the job. A manual run does not need the variable, so you can test the runner first. |
| A push that changes only docs starts no build | The build reads no docs. |
| **Decided (owner, 2026-12-25):** the runner has a WSL distribution of its own, with no Windows drives | `make` and the pinned tools run in Linux only. In the distribution for daily work, a bad job could read all of `C:`. |
| **Decided (owner, 2026-12-25):** the owner starts the runner by hand. It is not a service | A runner that is off cannot run a bad job. |
| `DS_DISCS` is in the `.env` file of the runner | No personal path is in git. |
| The guard kills the runner, and does not only fail | The runner treats the guard as a step. After a failed step, a step with `if: always()` still runs (read in `StepsRunner.cs` and `JobExtension.cs` of `actions/runner`, 2026-12-25). |

The build shows a failure after the merge, not before it. Run the script by hand
on a branch before you merge it.

## Set up the runner

Only the owner can do these steps. Do them in this order. **Do step 1 before you
register the runner.** These steps were not tried on a new distribution.

### 1. Check the repository settings

In **Settings > Actions > General**:

- **Approval for running fork pull request workflows from contributors**: select
  **Require approval for all external contributors**. On 2026-12-25 the setting
  was "first-time contributors". With that value, a person with one merged pull
  request can run a workflow with no approval.
- **Workflow permissions**: keep **Read repository contents and packages
  permissions**. Keep "Allow GitHub Actions to create and approve pull requests"
  off. Both were correct on 2026-12-25.

In **Settings > Collaborators**: a person with write access can push a
branch with a workflow, and that needs no approval. On 2026-12-25 the owner was
the only one.

Before you approve a run of a pull request, read its changes in
`.github/workflows/` and `tools/`. Do not approve a workflow with `self-hosted`.

### 2. Make a separate WSL distribution

In PowerShell:

```powershell
wsl --install Ubuntu --name ds-runner
```

Make a user when it asks. In the new distribution, install the host tools:

```sh
sudo apt update
sudo apt install make curl unzip patch python3 cmake gcc g++ git
```

### 3. Copy the discs

Do this while the Windows drives are still available:

```sh
sudo mkdir -p /srv/discs
sudo cp "/mnt/<path to the repo>/inputs/discs/"*.cue "/mnt/<path to the repo>/inputs/discs/"*.bin /srv/discs/
sudo chmod -R a+rX,go-w /srv/discs
```

### 4. Install the guard

```sh
sudo install -m 755 "/mnt/<path to the repo>/tools/runner-guard.sh" /usr/local/bin/ds-runner-guard.sh
```

Install it again after a change to `tools/runner-guard.sh`. The runner does not
take the new file from git, and that is intended.

### 5. Make a user with no `sudo`, and close the Windows access

```sh
sudo adduser --disabled-password --gecos "" runner
sudoedit /etc/wsl.conf
```

Write this in `/etc/wsl.conf`:

```ini
[boot]
systemd=true
[automount]
enabled=false
mountFsTab=false
[interop]
enabled=false
appendWindowsPath=false
[user]
default=runner
```

In PowerShell, stop the distribution and start it again:

```powershell
wsl --terminate ds-runner
wsl -d ds-runner --cd ~
```

Check it. `ls /mnt/c` must show no files, `cmd.exe /c ver` must fail, and `sudo -v`
must fail. For later work as root, use `wsl -d ds-runner -u root`.

### 6. Get the pinned tools

As the user `runner`:

```sh
git clone https://github.com/kerokline/DragonSeeds.git ~/setup
cd ~/setup && sh tools/setup.sh
DS_DISCS=/srv/discs bash tools/disc-build.sh
```

The last line must print `all images match.` Do not go on before it does. Run
`tools/setup.sh` again after a change to its pins. For most tools, that script tests
only that the tool is there. So delete the folder of the changed tool first.

### 7. Register the runner

1. Open **Settings > Actions > Runners > New self-hosted runner**. Select **Linux**
   and **x64**.
2. As the user `runner`, run the **Download** commands of that page, with the hash
   check.
3. Run the `config.sh` command of that page, and add the label:
   `./config.sh --url https://github.com/kerokline/DragonSeeds --token <token> --labels dragonseeds-disc`
4. **Before you start the runner**, add these lines to the file `.env` in its folder:

   ```sh
   DS_DISCS=/srv/discs
   ACTIONS_RUNNER_HOOK_JOB_STARTED=/usr/local/bin/ds-runner-guard.sh
   ```

5. Start the runner with `./run.sh`. It reads `.env` only when it starts.

The token is a secret and expires after one hour. Do not write it in a file.

### 8. Test it, and turn it on

1. Open **Actions > disc build > Run workflow**, on `main`. The log must show
   `runner-guard: accepted` and 16 lines with `OK`.
2. Test the guard. Push a branch with a workflow that has `on: push`, `runs-on:
   self-hosted`, and one step with `if: always()` that prints a word. The runner must
   stop, and the word must not be in the log. Delete the branch.
3. Start the runner again. In **Settings > Secrets and variables > Actions >
   Variables**, make the variable `DISC_RUNNER` with the value `on`.

## Use it

- The runner works only while `./run.sh` runs. Start it when you want builds, and
  stop it with Ctrl+C. Do not install it as a service (`svc.sh`).
- If the machine is off for a long time, set `DISC_RUNNER` to `off`. If not, a push
  waits 24 hours and then fails.
- If a build fails, read `build/disc-build-<disc>.log` in the work folder of the
  runner before the next run. The next run deletes it. Do not paste it in an issue.
- If the runner stopped and the log shows `runner-guard: REFUSED`, find the
  workflow run before you start the runner again.
- To remove the runner, delete it in **Settings > Actions > Runners**, set
  `DISC_RUNNER` to `off`, and run `wsl --unregister ds-runner`. That command
  deletes all files of that distribution.

## What was checked

All on 2026-12-25, in WSL (Ubuntu 26.04), with a copy of the repo in the Linux
file system and the two discs of [`discs.md`](discs.md).

| Check | Result |
|---|---|
| `bash tools/disc-build.sh --clean`, US and JP | 8 of 8 images for each disc, exit 0, 2 minutes |
| The loop limit `2` changed to `3` in `src/job/cm/800A1994.c` | `JOB/CM.X: FAILED` on both discs, exit 1 |
| The file restored, no `--clean` | 8 of 8 for each disc, exit 0 |
| A false `make` that passes but prints 7 `OK` lines | exit 1, and its other output is not printed |
| A false `make` that is longer than the time limit | exit 1 |
| No disc, no tools | exit 2 |
| The guard below processes with the names `Runner.Listener` and `Runner.Worker` | It accepted a push and a manual run of `main`. It refused six other cases, and the next step did not run. The cases include `pull_request`, `pull_request_target`, another branch and another workflow. |

`make` stops at the first image that fails. So the images after it have no result,
and the script lists them as "no OK".

Not checked: a run on a real runner, the setup steps on a new distribution, and the
guard in the real runner program.
