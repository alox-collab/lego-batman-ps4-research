# Feasibility Note: Native PS4 Port vs. Compatibility Layer

- **Date:** 2026-12-15
- **Status:** Draft, Phase 1 (Initial Research)
- **Scope:** Initial feasibility assessment and first test observation
- **Update (2026-12-15, evening):** OrbisDesk is no longer the primary approach. This note records what was observed; the current direction is in `docs/strategy-ps4-directions.md`.

Each statement below is labeled **[Confirmed]**, **[Observation]** or **[Hypothesis]**, as required by the project rule in `RESEARCH_PLAN.md`.

---

## 1. Question

Can LEGO Batman: Legacy of the Dark Knight be made to run on PS4 through (a) a native port, or (b) a compatibility layer?

## 2. Findings

### 2.1 What a native port requires

- **[Hypothesis]** A native PS4 build needs the game's source code (or an equivalent licensed codebase) so it can be recompiled for the PS4 CPU, graphics API and operating system. A finished Windows `.exe` cannot be converted into a native PS4 program by community methods.
- **[Hypothesis]** Official PS4 development tools are available only to licensed developers. Community homebrew toolchains (for example OpenOrbis) are meant for building new programs from source, not for converting existing commercial binaries. This should be checked against each toolchain's own documentation.
- **[Hypothesis]** Without source code access, a community-led native port is not feasible.

### 2.2 Compatibility layer route

- **[Hypothesis]** Without source code, the only remaining way to run a Windows game on PS4 hardware is a compatibility layer (such as Wine). The project owner has decided not to rely on a third-party Windows emulator for the final goal, so this route is used here for **testing only**.

## 3. Test Observation: first run on OrbisDesk

- **[Observation]** Date: 2026-12-15, about 04:33 local time (Asia/Tehran).
- **[Observation]** The Windows installation folder of the game was copied to the console (import folder: `/data/orbisdesk/import`).
- **[Observation]** Running `LEGOBatmanLotDK.exe` (417.50 KB) in OrbisDesk showed an error dialog stating that the **Microsoft Visual C++ 2015-2022 Redistributable (x64)** is required.
- **[Observation]** The on-screen overlay at that moment showed: RAM 175 MB used of 6144 MB; VRAM 24 MB used of 2560 MB; CPU usage 1%; CPU temperature 75 °C; SOC temperature 70 °C; 765 threads.
- **[Observation]** A drive `Z:` appears in the file manager, which suggests, but does not prove, that OrbisDesk runs a Wine-based layer.
- **[Observation]** OrbisDesk logs (`run-0016`, `run-0017`, `run-0018`; app version 04.56, release BETA-1) show a Wine-based environment: wineserver, `ntdll.dll`, a `Z:` drive, and a Vulkan driver reporting "AMD Liverpool (PS4)". The guest had about 5.2 GB of memory in total.
- **[Observation]** In all three runs, `LEGOBatmanLotDK.exe` opened a standard dialog window (class `#32770`) within about 76-94 ms and then exited with status 9001. The exit callers are all inside `LEGOBatmanLotDK.exe`.
- **[Hypothesis]** The missing-component dialog is therefore shown by the game's own executable, not by OrbisDesk's launcher. This corrects an earlier hypothesis in this note. The dialog text itself is not in the logs; it is only known from the owner's screenshot.
- **[Observation]** In runs 0017 to 0019, `VC_redist.x64.exe` did start: its installer window ("Microsoft Visual C++ 2015-2022 Redistributable (x64) - 14.44.35211 Setup") was created and all its processes exited with status 0.
- **[Observation]** The words "Setup Failed" and "Setup Successful" in the logs are text labels that the installer creates for all of its screens at start-up. They do not show the outcome. An earlier version of this note wrongly treated "Setup Failed" as a failure result; that was a misreading.
- **[Observation]** The logs show `compat32_probe native32=0` and `world_failed status=0xc0000225`, but each `world_failed` is followed by a created 32-bit environment ("bridge world created status=0", "emulating i386"). So 32-bit programs do run in OrbisDesk. An earlier hypothesis that 32-bit support is missing is not supported by the logs.
- **[Observation]** In every run, loading `bafunctions.dll` from the installer's temporary folder failed with status `c0000135` (a dependency was not found). Its effect on the installation is unknown.
- **[Observation, owner-reported]** About 05:51 local time: the owner reported that the installer said the setup succeeded, and that the game still shows the same missing-component error. No screenshot of the installer's final screen or newer log was provided, so this is not independently verified.
- **[Hypothesis]** The game's own check may look for the runtime in a place (for example a registry key or a system DLL) that the installer did not create under OrbisDesk, even though the installer reported success. Unconfirmed.
- **[Observation]** About 07:45 local time: a screen recording of the file manager showing `C:\windows\system32` (758 items) shows `vcruntime140.dll` (72 KB), `vcruntime140_1.dll` (92 KB) and `msvcp140.dll` (1.59 MB), all dated 12/15/2026 05:41. Related files such as `msvcp140_1.dll` and `msvcp140_2.dll` also appear in the list (read from low-resolution frames). So the runtime DLL files are present in this environment.
- **[Observation]** Almost every DLL in that folder has the same date and time (12/15/2026 05:40-05:41), and a few files are dated 12/10/2026 11:29.
- **[Hypothesis]** These runtime DLLs are part of OrbisDesk's own Wine-based file set, written when OrbisDesk was updated, and not files created by Microsoft's installer. The sizes (for example 1.59 MB for `msvcp140.dll`) also look different from Microsoft's own files, but this was not checked against a reference copy.
- **[Observation, owner-reported]** About 07:48 local time: the owner reported that the Microsoft installer's final screen said the setup succeeded, and that the game still shows the same error.
- **[Hypothesis]** Because the DLL files exist and the launcher still reports the runtime missing, the launcher is probably checking something other than the DLL files themselves, for example a registry entry or a file version that Microsoft's installer would normally record. Which one is not identified.
- **[Observation, owner-reported]** About 14:45-14:56 local time: the owner sent a text transcription (not raw screenshots) of three things:
  1. The folder `C:\users\orbis\AppData\Local\Temp` holds three x64 installer logs (`dd_vcredist_amd64_...`, dated 04:59, 05:01 and 05:43, about 12 KB each) and three x86 logs dated 12/10/2026 12:30 (one main log plus two package logs, `vcRuntimeMinimum_x86` and `vcRuntimeAdditional_x86`, about 32 KB and 35 KB). There are **no package logs for the x64 runs**.
  2. The registry key `HKLM\Software\Microsoft\VisualStudio\14.0\VC\Runtimes\x64` exists with `Installed = 1` and `Version = 14.42.34433.0`. (The transcription shows the build number as hex 0x8661 and decimal 34433, which do not match each other; the version string agrees with 34433.)
  3. The game's `Engine` folder contains only `Binaries`, `Content`, `Plugins` and `Programs`, with no `Extras` folder.
- **[Observation]** The installer used in the tests is version 14.44.35211 (from the logs), which is newer than the registered 14.42.34433.
- **[Hypothesis]** The x64 installer opened its window but did not run its packages (no package logs), so the registered runtime is still the older 14.42 one, probably set up by OrbisDesk around 12/10 (the x86 logs from that date show a real package run). The launcher may need a newer version than 14.42.34433, or may check something else. Unconfirmed until the installer's own log is read.
- **[Observation, from screen recordings]** About 15:10-15:12 local time the owner recorded installer logs open in Notepad. The two x64 logs recorded (04:59 and 05:01) show:
  - The bundle is Microsoft Visual C++ 2015-2022 Redistributable (x64) 14.44.35211, run from `Z:\orbisdesk\VC_redist.x64.exe`.
  - The condition `(VersionNT64) AND NOT (Arm64_Check = "ARM64")` evaluates to **false**. Every package, including `vcRuntimeMinimum_x64` and `vcRuntimeAdditional_x64`, is planned as "Absent" with "execute: None".
  - The final variable list contains `VersionNT = 10.0.0.0` and `Arm64_Check = AMD64`, but **no `VersionNT64` variable**.
  - The bundle still cached itself, registered an Uninstall entry, and finished with "Apply complete, result: 0x0" and "Exit code: 0x0".
  - The first run used action Install (`WixBundleAction = 5`, `WixBundleInstalled = 0`). The second run used action Repair (`WixBundleAction = 7`, `WixBundleInstalled = 1`) and again planned nothing.
- **[Observation, from screen recordings]** The x86 logs from 12/10/2026 12:30 (Visual C++ 2012 x86, 11.0.61030) show packages planned for Install, files written to `C:\windows\syswow64`, and values written under `...\VisualStudio\11.0\VC\Runtimes\x86`. So a 32-bit runtime installer did complete an installation in this environment.
- **[Hypothesis]** The x64 installer skips its packages because OrbisDesk's 32-bit environment does not tell the installer that the operating system is 64-bit (`VersionNT64` is missing). The "success" message then means nothing was installed. This fits the missing package logs and the unchanged registry version (14.42.34433). Unconfirmed; the OrbisDesk developers could confirm it.
- **[Not recorded]** The log of the 05:43 run.
- **[Owner-reported]** About 07:35 local time: the OrbisDesk developer replied that they would not investigate further, and gave their opinion that the game is highly unlikely to run even if every issue were resolved. This is a third-party opinion, not a verified test result. The owner also paused testing for now.
- **[Observation]** About 05:47 local time: `run-0019.log` shows `app_version=04.68 release=BETA-2`, so the update was installed. The installer ran, and `LEGOBatmanLotDK.exe` was launched twice afterwards. Both times it opened a dialog (class `#32770`) within about 75-90 ms and exited with status 9001, the same as with 04.56. The code locations that call the exit differ slightly from 04.56, but the meaning of that is unknown. The 04.68 release notes do not mention 32-bit support or the Visual C++ runtime.
- **[Not yet tested]** Whether the game launches once the runtime requirement is satisfied by some other method.

## 4. Open Questions

1. The runtime DLLs exist and the installer reported success, yet the launcher still reports the runtime as missing. What does the launcher's check look at (for example a registry entry or a file version), and does OrbisDesk provide it? The OrbisDesk developer declined to investigate; other OrbisDesk users may know.
2. Which graphics API does the game require? Identify it from official sources.
3. What are the official minimum memory and GPU requirements, compared with the roughly 6 GB RAM and 2.5 GB VRAM seen in the overlay?
4. Is any official or public source code or SDK access available?
5. What exactly is OrbisDesk, and does it use Wine? Verify from its own documentation.

## 5. Preliminary Conclusion

- **[Observation]** Testing is paused. The only test so far stopped at the launcher's prerequisite check, so there is no evidence yet about whether the game itself could run.
- **[Hypothesis]** A native community port is very unlikely to be feasible without source code access.
- **[Hypothesis]** The game may also exceed the memory and graphics capabilities of PS4 hardware, even through a compatibility layer. This is unverified until the official requirements are collected.
- No working result is claimed. This note will be updated as each open question is answered.

## 6. Next Steps

- Testing is paused. If it resumes, ask the wider OrbisDesk community how the Visual C++ runtime should be registered, and record the answer.
- Collect the official system requirements (Phase 2).
- Update this note and `PROJECT_STATUS.md` with confirmed findings.
