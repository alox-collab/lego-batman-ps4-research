# Execution Plan: One Route, One Backup

- **Date:** 2026-12-16
- **Console:** original PS4, firmware 9.00, GoldHEN 2.4b18.7
- **Goal:** the first successful execution of LEGO Batman on this console. The first result may be limited.
- **Companion documents:** `docs/route-decision.md` (the comparison), `docs/clean-install-and-recovery.md` (install, cleanup, reset), `tools/wine-probe/` (our two test programs).

Labels: **[Reported]** from the project's own README, not run by us. **[Observation]** from the owner's logs. **[Hypothesis]** my reasoning. **[Unknown]** not stated by sources.

## The copy of the game

The PC copy the owner currently has is a repack that was not purchased. This project does not run it, analyse it, test with it or modify it, and will not use Steam emulators or any DRM workaround for this game. Milestones 1 and 2 below need **no game at all**. The game is bought only after milestone 2 (see the gate at the end).

## Primary route: WinePS4

| Question | Answer |
|---|---|
| **What we need** | GoldHEN 2.4b18.7 with FTP on; the latest `WinePS4-vXX.YY.pkg`; our `wine-probe.exe` and `mem-probe.exe`; a USB keyboard helps (without one, programs get no Enter, Esc, Tab or arrow keys). |
| **Already available** | A documented install: copy the `.pkg` to `/data/pkg`, install with GoldHEN's Package Installer, start from the home screen. It targets the base PS4. Steam signs in and downloads. GTA IV and Bully: Scholarship Edition are reported to play. Task Manager and logs are built in (`wine.log`, `hang.log`, `crash.log`). [Reported] |
| **Broken or unverified** | Firmware 9.00 support: not stated. Memory: about 1 GiB for all of an app's processes, seven processes in total. Direct3D 12: not supported in its README. No AVX2 on the Jaguar. Whether Denuvo accepts this environment: unknown. A Unreal launcher starts a second process, which uses up the process budget. [Hypothesis] |
| **What you do on the PS4** | Install WinePS4 (see `docs/clean-install-and-recovery.md`), start it, copy the two probe programs to `/data`, open each from Files, then copy `probe-report.txt` and `mem-report.txt` and `/data/WinePS4/wine.log` to the laptop over FTP and send them. |
| **What I do** | Read the reports and logs, write the measured numbers into the repository, check whether the D3D12 gap can be closed with the vkd3d work in ps4-kit, draft the message to the WinePS4 developer, and write further small test programs only when a result needs one. |
| **First measurable success** | `probe-report.txt` exists on the console and shows memory, CPU features and the Direct3D 12 result. That is milestone 1 and 2a. |

## Backup route: OrbisDesk (when its fix arrives)

| Question | Answer |
|---|---|
| **What we need** | The developer's fix for the x64 Visual C++ installer problem. |
| **Already available** | It is installed. It is the only environment shown to start Windows programs on this console at firmware 9.00. [Observation] |
| **Broken or unverified** | The x64 runtime installer ran in a 32-bit layer and installed nothing (`VersionNT64` missing from the installer's variables). A fix is pending. Some leftover directories are not removing properly. |
| **What you do** | Nothing now. Do not delete its folders over FTP (see the danger note in the recovery guide). When the developer announces the fix, install the update and run the same two probes. |
| **What I do** | Keep the bug report and the log analysis ready, compare its probe results with WinePS4's. |
| **First measurable success** | The x64 Visual C++ redistributable installs (its log shows the x64 packages installed), then the probes write reports. |

Not chosen: PCPS4 (third; tested on one base console, Steam not launchable in the package), a native PS4 compatibility prototype of our own (it would repeat what the Wine projects already do), direct Unreal asset inspection (runs nothing; needs a purchased copy). Details in `docs/route-decision.md`.

## Milestones

| # | Milestone | Success looks like | Needs the game |
|---|---|---|---|
| 1 | A Windows program runs on the console | `probe-report.txt` written | No |
| 2 | Hardware measured | Memory, AVX2 and Direct3D 12 numbers recorded; `mem-report.txt` gives the memory ceiling | No |
| 3 | Investigate the game | Engine version, dependencies and requirements from the purchased copy and public sources | Yes (purchased) |
| 4 | Smallest game execution | The launcher starts through the real Steam or Epic client and the log shows how far start-up gets, including any failure and its cause | Yes (purchased) |
| 5 | Optimisation | Only after 4 | Yes |

## Honest expectation

Milestones 1 and 2 are realistic within days. Milestone 4 is blocked by two things the evidence shows: a memory limit far below the game's needs, and no Direct3D 12 in the WinePS4 README. Milestone 2 measures both. A failure at milestone 4 will still give a precise reason, which is the evidence for contacting the rights holders.

## The money gate

Buy the game only if milestone 2 shows the memory and graphics gaps can plausibly be closed. If the measured ceiling is far below what the game needs, purchasing it does not make it run, and the result goes into the report instead.
