# Feasibility Note: Native PS4 Port vs. Compatibility Layer

- **Date:** 2026-12-15
- **Status:** Draft, Phase 1 (Initial Research)
- **Scope:** Initial feasibility assessment and first test observation

Each statement below is labeled **[Confirmed]**, **[Observation]** or **[Hypothesis]**, as required by the project rule in `RESEARCH_PLAN.md`.

---

## 1. Question

Can LEGO Batman: Legacy of the Dark Knight be made to run on PS4 through (a) a native port, or (b) a compatibility layer?

## 2. Findings

### 2.1 Source code availability

- **[Confirmed]** `README.md` and `PROJECT_STATUS.md` both list source code availability as "Unknown".
- **[Hypothesis]** The source code is held by the developer and publisher and is not publicly available. No public source has been identified yet. This needs verification in Phase 2.

### 2.2 What a native port requires

- **[Hypothesis]** A native PS4 build needs the game's source code (or an equivalent licensed codebase) so it can be recompiled for the PS4 CPU, graphics API and operating system. A finished Windows `.exe` cannot be converted into a native PS4 program by community methods.
- **[Hypothesis]** Official PS4 development tools are available only to licensed developers. Community homebrew toolchains (for example OpenOrbis) are meant for building new programs from source, not for converting existing commercial binaries. This should be checked against each toolchain's own documentation.
- **[Hypothesis]** Without source code access, a community-led native port is not feasible.

### 2.3 Compatibility layer route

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
- **[Observation]** In runs 0017 and 0018, `VC_redist.x64.exe` did start (a Windows Installer bootstrapper window appeared) but ended with a "Setup Failed" window text. The logs show `world_failed status=0xc0000225` for the 32-bit side, `compat32_probe native32=0`, and a failure to load `bafunctions.dll` (status `c0000135`, a missing dependency).
- **[Hypothesis]** The redistributable installer is a 32-bit program that unpacks and runs 32-bit parts. OrbisDesk's 32-bit support may be missing or incomplete in this version, which would explain why the installer fails. Unconfirmed.
- **[Not yet tested]** Whether the game launches once the runtime requirement is satisfied by some other method.

## 4. Open Questions

1. Does OrbisDesk 04.56 BETA-1 support 32-bit programs, and how should the Visual C++ runtime be installed there? Check OrbisDesk's own documentation or community.
2. Which graphics API does the game require? Identify it from official sources.
3. What are the official minimum memory and GPU requirements, compared with the roughly 6 GB RAM and 2.5 GB VRAM seen in the overlay?
4. Is any official or public source code or SDK access available?
5. What exactly is OrbisDesk, and does it use Wine? Verify from its own documentation.

## 5. Preliminary Conclusion

- **[Hypothesis]** A native community port is very unlikely to be feasible without source code access.
- **[Hypothesis]** The game may also exceed the memory and graphics capabilities of PS4 hardware, even through a compatibility layer. This is unverified until the official requirements are collected.
- No working result is claimed. This note will be updated as each open question is answered.

## 6. Next Steps

- Find out whether OrbisDesk supports 32-bit installers and how runtime components are installed, then retry and record the result.
- Collect the official system requirements (Phase 2).
- Update this note and `PROJECT_STATUS.md` with confirmed findings.
