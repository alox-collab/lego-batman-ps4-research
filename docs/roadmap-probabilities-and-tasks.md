# Roadmap: Success Estimates, Open-Source Survey and Tasks

- **Date:** 2026-12-16
- **Console (owner statement):** original ("FAT") PS4, firmware 9.00, GoldHEN
- **Goal (unchanged):** the most realistic way to a playable LEGO Batman experience on this console.
- **Update 2026-12-16:** the primary plan is now `docs/original-game-research-plan.md`. Direction C in this document is the fallback. Gates G1 to G3 of the primary plan are the same as M0 to M4 here.

Labels: **[Confirmed]** stated by a source I read. **[Reported]** from docs or articles I read but did not run or verify. **[Hypothesis]** my reasoning, not verified. **[Estimate]** my own judgement. Percentages are estimates, not measurements. They will be revised after M1.

---

## 1. The original FAT PS4 changes the picture

| Fact | Label |
|---|---|
| The ps4-kit GPU document says its measurements were taken on a **base PS4 at firmware 9.00**. It reports Breath of the Wild (Cemu port) at about 20.7 FPS with the render thread 99–100% busy, and about 2 µs per Vulkan draw call on a 1.6 GHz Jaguar. | [Reported] (`docs/gpu-thread-performance.md` in ps4-kit; not run by me) |
| ps4-kit's ReXGlue document gives 9–11 µs per draw on a **2.1 GHz** Jaguar (that is the Pro's clock). The base console's CPU is about 1.6 GHz, so the same code is probably roughly a quarter slower. | [Hypothesis] |
| mw3-recomp was tested on a PS4 Pro only. Its results do not carry over to your console. | [Reported] |
| PS4 memory: 8 GB GDDR5 shared. ps4-kit documents a system-pool main heap cap of 256–512 MiB plus direct-memory heaps. | [Confirmed] / [Reported] |

Consequence: your firmware and console type are the ones ps4-kit's author measured on for the GPU work. That is good news for Direction C. It does not change the size gap to LEGO Batman.

---

## 2. Success estimates

Definitions:
- **Technical feasibility:** can the idea work in principle, ignoring who does the work?
- **Working prototype:** will we get a small thing running on your FAT console?
- **Acceptable performance:** will that thing run at a steady 30 FPS (a stated, modest target)?
- **Playable LEGO Batman on your console:** the real game, playable, on your FAT PS4.

| Direction | Technical feasibility | Working prototype | Acceptable performance | Playable LEGO Batman on your PS4 | What it is based on |
|---|---|---|---|---|---|
| **A. Official-style native port** | 90% for a studio with source and Sony's tools; **under 1% for us** | under 1% | n/a | **under 1%** | Needs source code, Epic's console code and Sony's SDK. Other studios ship Unreal games on PS4, but access is held by the rights holders. |
| **B. Run the PC build under another environment** | under 2% | about 3% for a tiny Windows test program; 0% for the game | under 1% | **under 0.5%** | 16 GB RAM minimum against 8 GB shared, desktop CPU class against 1.6 GHz Jaguar, and the Steam build carries Denuvo, which this project will not bypass. D3D12-on-Vulkan exists in ps4-kit, but that fixes only one of the gaps. |
| **C. New native game on ps4-kit (original content), LEGO-style** | 85% | **65%** that the M1 test packages run on your FAT console | 45% for a small scene (a few hundred draws, a few characters) | **0% for the real game.** About 10% for a small original playable level in a LEGO-style look within 12+ months | ps4-kit has reported measurements on a base PS4 at 9.00. Risks: your exact console and GoldHEN version, a beginner learning curve, and the 6 GB laptop. Uses original assets only (no LEGO or Batman content). |
| **D. Godot-based original prototype on PS4** | 60% | 40% | 30% | 0% for the real game; about 8% for a small original level | ps4-kit lists a Godot port among its ports. I did not check which Godot version or its maturity. It would save engine work but may be heavy for a base PS4. |
| **E. Study unofficial mobile or community ports for techniques** | 90% that something useful is learned | n/a | n/a | **0% by itself** | It is knowledge, not a route. See section 3. |

Overall, to be direct: **the chance that the real LEGO Batman: Legacy of the Dark Knight becomes playable on your original PS4 by any route we can legally take is effectively zero.** The realistic prize is a native PS4 program that you build and understand, with a possible small original LEGO-style level. That is a different thing from the game, and the doc will not pretend otherwise.

---

## 3. What exists that we can learn from or reuse

Four classes, as requested: (1) open-source code we can study or reuse under its licence, (2) public tools and techniques, (3) proprietary assets we cannot reuse, (4) unclear.

| Project | Class | What I found | Use for us |
|---|---|---|---|
| **the-drk/ps4-kit** (MIT) | 1 | Shared PS4 base on OpenOrbis. Mesa RADV Vulkan, vkd3d D3D12, runtime, packaging, benchmarks. Measured on base PS4 at 9.00. [Reported] | **Main base for C.** |
| **the-drk/mw3-recomp** (GPL-3.0) | 1 (code) / 3 (needs the user's own Xbox 360 files) | Xbox 360 MW3 campaign recompiled to PS4. Alpha, PS4 Pro. [Reported] | Learn how Vulkan, shader caches and memory mimicry are done. Not a route for LEGO Batman. GPL-3.0 means anything we copy from it must be released under GPL too. |
| **ReXGlue ports** (Gears of War 2 = UE3, Max Payne 3, Vigilante 8) | 1 / 2 | Draw-call cost numbers on a Jaguar core. [Reported] | Real CPU budget data. |
| **OpenOrbis PS4 Toolchain** (GPLv3) | 1 | The base toolchain, no Sony SDK. [Confirmed] | Tooling. |
| **Godot** (MIT engine) | 1 | The engine is open source. ps4-kit lists a Godot port. Godot also offers official console export through the Godot Foundation, but that is for approved console developer accounts, which we do not have. [Reported] | Candidate engine for D. |
| **Unofficial Android port of LEGO Marvel Super Heroes (2013 PC version)**, by "ttom795" | 4 (unclear) | An enthusiast's unofficial port of the 2013 PC game to Android. Needs Android 9+, **64-bit ARM**, Vulkan 1.1, 3 GB RAM, about 12 GB storage, and game files from your own Steam copy. The article links a GitHub source but I could not confirm its destination, licence or method. [Reported, one article] | Worth reading **if** its source is public and licensed: it may show how a 2013 LEGO PC game's rendering and files are handled on low-end hardware. **Limits:** it is a different, much older game; it is ARM64, so it cannot run on the PS4's x86-64 CPU; and it depends on the user's own game files. I have not found its repo, so this stays "unclear" until you send me the link. |
| **AndroidPS4** | 4 | Mentioned once in ps4-kit docs as a port that runs Android's runtime (ART) on PS4. I found nothing else. [Reported, one line] | An Android runtime on PS4 would not run ARM64 apps either, so it does not unlock mobile ports. Needs investigation before any claim. |
| **LEGO Batman: Legacy of the Dark Knight** | 3 | The PC version is verified on Steam Deck per headlines (not opened). I found **no mobile port, no unofficial port and no open-source project** for this game. | Nothing to reuse. |
| Open-source LEGO-style tools (Godot brick frameworks, various small brick games) | 4 | Search returned small hobby projects. I opened none of them. | Possible source of original brick-style models and prototypes, each needing a licence check. |

---

## 4. Roadmap with measurable milestones

| Milestone | Pass condition (evidence) | Needs | Estimate |
|---|---|---|---|
| **M0: console facts** | Photo of the console label (model CUH number), screenshot of System Information (firmware), GoldHEN version. | Console only | 99% |
| **M1: kit-test runs on your FAT** | `ps4-kit-test-pkg` built by GitHub Actions installs and runs; `/data/ps4-kit/kit-test.log` saved. | Laptop (browser, FTP) and console | 65% |
| **M2: Vulkan picture on your FAT** | `vulkan-test` shows its picture; screen recording. | Same as M1 | 55% |
| **M3: our own "hello triangle"** | A package we build (via GitHub Actions) with our own code shows a coloured shape moved by the controller. | M1, M2 | 40% |
| **M4: budget report** | Measured: allocatable memory, draw calls per frame at 30 FPS, triangles per frame. Short report in `reports/`. | M1–M3 | 35% |
| **M5: original LEGO-style test scene** | About 30 own-made brick-style models on screen at 30 FPS on your FAT. Original models only. | M4 | 20% |

M1 decides everything after it. If M1 fails on your console, we diagnose with the logs and the next steps change.

---

## 5. Your task list (step by step)

You do not need advanced knowledge. Do the tasks in order. Stop and send me what you see if anything is unclear.

### Priority 1: collect console facts (console only, 10 minutes)
1. On the PS4: **Settings > System > System Information**. Write down or photograph: model, system software version.
2. Look at the label on the back or bottom of the console. Photograph the model number (it looks like CUH-1xxx). Original consoles are CUH-10xx, 11xx or 12xx.
3. Note the GoldHEN version shown when GoldHEN loads (its menu or splash screen).
4. Note free storage: **Settings > Storage**.
5. **Send me:** the photos, the numbers and the GoldHEN version.

### Priority 2: GitHub tasks (laptop, browser only, no downloads)
1. Log in to GitHub. Open `https://github.com/the-drk/mw3-recomp` and click **Fork**.
2. In your fork open the **Actions** tab. Enable workflows if it asks.
3. **Before you run anything:** open `.github/workflows/ps4-kit-test.yml` and send me its text, or tell me you want me to check it again. It is third-party code that runs in your own GitHub account and downloads an unofficial image.
4. After my OK: choose the workflow `ps4-kit-test`, click **Run workflow**. Wait (up to about 90 minutes). Do not close the account page; closing the tab is fine.
5. When it is green, open the run and download the artifacts `ps4-kit-test-pkg` and `vulkan-test` (zip files).

### Priority 3: laptop tool you need to install
- An FTP program such as **FileZilla** or **WinSCP** (downloaded from its official site). Check the installer for bundled extras and decline them.
- You do not need to build anything on the HP 2540p. Do not install WSL or compilers for this.

### Priority 4: put the package on the console (laptop and console)
I will confirm the exact GoldHEN menu names for installing a package before you do this step, so I do not guess them. In outline:
1. Put the laptop and the PS4 on the same network. On the PS4 find its IP address (**Settings > Network > View Connection Status**).
2. Turn on GoldHEN's FTP server (ps4-kit uses port 2121).
3. In the FTP program, connect to the PS4's IP address on port 2121 and upload the `.pkg`.
4. Install the package on the console, then start it.
5. Send me: a video or photos of what appears, and the file `/data/ps4-kit/kit-test.log` (download it through the same FTP program).

### What to avoid (risk to your console)
- Do not update the firmware above 9.00. Updating removes the ability to run homebrew.
- Do not sign in to PlayStation Network or play online while the console is modified, because of the ban risk (this is general community guidance, not something I verified for this console).
- Do not install packages from unknown people. Do not run anything you have not first sent to me for review.
- Do not delete or move system folders on the console. Work only inside the folders named in these steps.
- Do not buy "unlock" tools, "licences" or paid homebrew.
- Do not put the console in a closed cabinet, and do not run long tests if it is very hot or loud. An old FAT console may overheat.
- Do not change console settings (overclock, fan, debug) that are not in these steps.
- Do not run a pirated copy of any game on this console for this project.

### Laptop or console?
- **Console only:** Priority 1 steps, GoldHEN menu steps, installing and running packages, reading the on-screen result.
- **Laptop only:** the GitHub steps, the FTP upload, saving logs.

---

## 6. Rules for reuse

- Code under MIT, BSD or similar: may be studied and reused with the licence notice kept.
- Code under GPL (OpenOrbis, mw3-recomp): may be studied; anything copied must be published under GPL.
- Game files, models, audio and textures from LEGO Batman or any commercial game: not reused, not extracted, not redistributed.
- Anything with unknown origin or licence (for example the Android LEGO Marvel port): read-only study until a licence is confirmed.

---

## 7. Working with GitHub

Tool access is explained in the chat reply for 2026-12-16 and is not stored here.

## Sources

- ps4-kit: https://github.com/the-drk/ps4-kit (docs read, not run)
- mw3-recomp: https://github.com/the-drk/mw3-recomp (docs read, not run)
- LEGO Marvel Super Heroes Android port (news): https://ixbt.games/en/news/2026/11/09/vmesto-urezannoi-mobilki-lego-marvel-super-heroes-spustia-13-let-perenesli-na-android-s-otkrytym-mirom.amp.html
- Godot console support: https://godotengine.org/consoles
- OpenOrbis: https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain
