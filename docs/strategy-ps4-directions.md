# Strategy: Directions Toward Running LEGO Batman on PS4

- **Date:** 2026-12-15
- **Status:** Working document, project open
- **Goal (unchanged):** Get LEGO Batman: Legacy of the Dark Knight running on PlayStation 4, ideally as a native PS4 application.
- **Decision recorded:** OrbisDesk is no longer the primary approach (see `reports/2026-12-15-feasibility-note.md` for what was observed).

Labels: **[Confirmed]** is stated by a source I read. **[Reported]** comes from a forum or news item that I could not check further. **[Hypothesis]** is not verified.

**Plain statement of limits:** a PC executable cannot be converted into a PS4 executable. The PS4 CPU uses the same x86-64 instruction set as a PC, but the operating system, system libraries and graphics API are different, and the game is far larger than the PS4's memory. Every direction below has to deal with that.

---

## 1. Starting Facts

| Item | Finding | Label |
|---|---|---|
| Engine | Unreal Engine 5 (version not stated). TT Games names World Partition, the Gameplay Ability System and a customised Sequencer. | [Confirmed] (Epic developer interview, Creative Bloq) |
| Platforms | PS5, Xbox Series and PC at launch, Switch 2 later. No PS4 version announced. | [Reported] (Gematsu) |
| PS4 hardware | 8-core AMD Jaguar CPU, 1.84 TFLOPS GPU, 8 GB GDDR5 (shared) | [Confirmed] (PlayStation tech specs) |
| Game minimum (PC) | 16 GB RAM, 4 GB GPU memory class, Intel Core i5-10600K class CPU | [Confirmed] (Steam page, see `reports/2026-12-15-official-requirements.md`) |
| Source code | No access confirmed | Owner statement |
| Copy protection on the PC build | Steam page lists Denuvo Anti-Tamper | [Confirmed] |
| Console | Original ("FAT") PS4 (not Slim, not Pro), firmware 9.00, GoldHEN 2.4b18.7; exact CUH model number not available | Owner statement (final) |
| Development machine | HP 2540p, Windows 10, 6 GB RAM; no hardware purchase planned | Owner statement |

---

## 2. The Three Directions

### A. Native PS4 port (official style)

- **What it needs:** the game's source code and project content (held by TT Games / Warner Bros. Games), an Unreal Engine 5 build with PS4 platform support, approved PS4 developer status, and Sony's development SDK.
- **[Confirmed]** Unreal Engine 5 lists PS4 among its operating systems (Wikipedia infobox), and Epic keeps PS4 development documentation. That documentation is available only to developers with approved PS4 developer status who have accepted a console NDA (Epic documentation page).
- **[Hypothesis, from background knowledge, not checked in this session]** Unreal Engine 5's headline features Nanite and Lumen are not available on PS4-class hardware, so a game built around them would need content rework. TT Games' article does not say whether this game uses them.
- **Biggest blocker: access.** Source code, console engine code and the Sony SDK are not obtainable by an individual.
- **Verdict:** the only path that could produce the real game, and it is closed to us.

### B. Alternative execution environment

- **Idea:** run the PC build under a different runtime on the PS4, for example Linux on the PS4 with a Windows-compatibility layer and a DirectX-to-Vulkan translator.
- **[Reported]** Vulkan on Linux on a PS4 was demonstrated in January 2017 (Linux 4.10 RC2, AMDGPU-PRO 16.50), after working around old GPU firmware (Softpedia). Which firmware versions allow this today was not checked.
- **[Reported]** A PS5 running Linux has been shown running a PC game (headline from TechSpot; the article was not opened). That is a much stronger machine and does not carry over to the PS4.
- **Biggest blocker: hardware capacity.** 8 GB shared memory against a 16 GB RAM plus 4 GB graphics-memory minimum, and a low-clock Jaguar CPU (about 1.6 GHz per Notebookcheck) against a desktop i5-10600K-class minimum. A translation layer adds overhead on top of that.
- **Also:** the PC build carries anti-tamper protection. This project does not work on bypassing it.
- **[Reported, docs read, not run]** The community project `the-drk/ps4-kit` already provides Direct3D 12 on top of Vulkan (vkd3d) with a DXGI swap chain on PS4, so a missing graphics API is no longer B's main open problem. What is still open is a Windows-API layer for a large UE5 binary, plus capacity.
- **Verdict:** technically credible as a concept, but the performance and memory gap is far too large for this game. M1 numbers will confirm or change this.

### C. Independent implementation, using the PC version only as reference

- **What can be used as reference:** public information (official requirements, interviews, trailers), and behaviour observed in a legitimately purchased copy, for personal study. Game data and code are copyrighted and cannot be redistributed or built into a public project.
- **What needs a new implementation:** the renderer for the PS4 GPU, audio, input, file system, physics, animation, gameplay rules, level streaming, UI and saves. In other words, a new engine and a new game that imitates the original.
- **What is lost without the source code:** readable gameplay logic (only compiled code exists), the editor-side Blueprint graphs and level setups (shipped only in cooked form), shader source (only compiled shaders), and any way to rebuild, patch or optimise the original. Assets are in formats built for current-generation rendering.
- **Biggest blocker: scale.** Rebuilding a modern UE5 game is a multi-year studio effort. The graphics path is less of a blocker than I first wrote: **[Reported, docs read, not run]** `the-drk/ps4-kit` carries Mesa RADV Vulkan for the PS4 GPU and a D3D12/vkd3d layer, but it has only been reported on a PS4 Pro, so it must be tested on firmware 9.00 and your console model.
- **Verdict:** the only direction fully in our hands. It will produce a new native PS4 program, not the original game.

---

## 3. How the Comparison Projects Differ

| Project | What it is | How it works | Why it does not transfer directly |
|---|---|---|---|
| XenonRecomp / Unleashed Recompiled | Xbox 360 game to PC | Static recompilation: converts the game's PowerPC executable into C++, then compiles it for the PC. It provides no runtime; shaders go through a separate tool; each game needs hand work on function boundaries and jump tables. | Our executable is already x86-64, so there is no CPU translation step to do. The hard parts are the operating system, the graphics API and the size of the game. It also moves a small, old game up to a stronger machine; we would move a large modern game down to a weaker one. |
| Liberty Recompiled (LibertyRecomp) | GTA IV Xbox 360 to PC, using the same tools | Early development; the README says it is not meant for public use. The user supplies their own legal copy of the game files, and no assets are distributed. | Shows the pattern (tooling plus user-supplied game files) and shows that even one older game is a long project. |
| mw3-recomp (the-drk) | Call of Duty MW3 (2011) campaign, Xbox 360 to native PS4, Alpha 2, tested on PS4 Pro | Ahead-of-time recompilation in the XenonRecomp style; Xbox 360 GPU commands translated to Vulkan through ps4-kit; shader caches; Xbox 360 memory mimicked in PS4 direct memory. User supplies own legal Xbox 360 files. GPL-3.0. One tester log shows a 50.6 FPS session average; stable 60 is not claimed. **[Reported, docs read, not run]** | Needs an Xbox 360 executable, which LEGO Batman does not have. It moves a 2011 game onto the PS4; we would move a 2026 UE5 game down. Useful as proof that a native Vulkan-based game runs on PS4 homebrew. |
| ps4-kit and ReXGlue ports (the-drk) | Shared PS4 homebrew base on OpenOrbis, plus ports (Gears of War 2, Max Payne 3, others) | Docs report about 9 to 11 microseconds per draw call on one core of the 2.1 GHz Jaguar, so frame rate follows draw count. **[Reported]** | Gives the first real PS4 CPU budget. LEGO Batman's draw counts are not measured and are likely far higher. |
| OpenOrbis toolchain and ioquake3-PS4 | Toolchain for building PS4 homebrew from source; a port of the open-source Quake III engine | Native port made possible because the engine's source code is available; the user supplies the game data (forum post by the author). | Shows what a native port looks like when the source exists. We do not have the source. |
| RPCS3 PS4 port (unofficial) | PS3 emulator ported to PS4 | Early stage: boots the PS3 firmware but runs no games. The article says the PS4 is weak for this job. | A caution about running heavy software on PS4 hardware. |

---

## 4. Recommendation

**Update 2026-12-16 (owner clarification):** the primary objective is the original game, not a new one. The primary plan is `docs/original-game-research-plan.md`; Direction C below is the fallback. The earlier wording "Strongest direction: C" reflects what is most achievable, not what the project is aiming at.

**Success estimates, an open-source and mobile-port survey, measurable milestones M0 to M5 and the task list for the owner are in `docs/roadmap-probabilities-and-tasks.md` (2026-12-16).** In short: the real game on the original PS4 is effectively 0%; Direction C on ps4-kit has about 65% for a working M1 prototype.

**Strongest direction: C, built on ps4-kit and measured first.** Use the existing community base (ps4-kit on OpenOrbis) instead of writing a runtime from zero, measure what your console really gives a native program (memory, CPU, Vulkan), then decide how much of a LEGO-style game fits. The PC game is a design reference only. M1 results also decide whether B deserves a closer look.

**Alternatives:** A (needs rights-holder and Sony access, so it is pursued only if that access appears) and B (more credible than first thought because of D3D12 on Vulkan, but gated on M1 numbers and a Windows-API layer).

### Smallest experiment on the current laptop

Do not build Mesa or the toolchain on the 6 GB laptop (ps4-kit expects Linux or WSL 2). Let GitHub build it: the `mw3-recomp` repo has a workflow `ps4-kit-test` that builds ps4-kit's asset-free test packages. Fork the repo, enable Actions, press "Run workflow" (first run can take up to 90 minutes), download the artifacts and install them with GoldHEN.

**Caution:** the workflow copies the OpenOrbis SDK from an unofficial, mutable Docker image (`xfangfang/pacbrew:latest`), and homebrew runs with high privileges on the console. Read the workflow first. I read the `kit-test` sources and found no network, delete or payload calls, but that is a read, not a guarantee.

### First milestone (M1): a measured native PS4 baseline

Pass only if all of this exists as evidence:
1. **M1a:** `ps4-kit-test-pkg` (built in GitHub Actions) installs and runs on your console (firmware 9.00, GoldHEN), and `/data/ps4-kit/kit-test.log` is saved.
2. **M1b:** `vulkan-test` shows its Vulkan picture through VideoOut (video recording).
3. **M1c:** the benchmark numbers and memory limits are copied into a report in `reports/`.

These packages were only reported tested on a PS4 Pro, so firmware 9.00 and your model are untested. A failure is also a valid result and gets recorded.

### What we need before attempting an actual game build

| Need | Why |
|---|---|
| Console specification (known: original PS4, firmware 9.00, GoldHEN 2.4b18.7; CUH number unavailable) | All tests assume the original model; the CUH number is no longer needed |
| Results of M1 | Real memory, CPU and graphics limits |
| A legitimately purchased copy of the PC game | Required for any study of its data formats; the current copy is not used for this |
| Exact Unreal Engine version | Needed to read its data formats and to plan any engine work |
| Source code, console engine access and Sony developer status | Only for Direction A; no route confirmed |

---

## Sources

- Epic, TT Games interview: https://www.unrealengine.com/developer-interviews/tt-games-brings-gotham-city-to-life-in-lego-batman-legacy-of-the-dark-knight
- Creative Bloq, UE5 and the game: https://www.creativebloq.com/3d/video-game-design/why-lego-batman-legacy-of-the-dark-knight-switched-to-unreal-engine-5
- PlayStation, PS4 tech specs: https://playstation.com/en-us/ps4/tech-specs
- Epic, development for PlayStation 4 in Unreal Engine: https://dev.epicgames.com/documentation/unreal-engine/development-for-playstation-4-in-unreal-engine
- Wikipedia, Unreal Engine 5: https://en.wikipedia.org/wiki/Unreal_Engine_5
- XenonRecomp README: https://cdn.jsdelivr.net/gh/hedge-dev/XenonRecomp@main/README.md
- LibertyRecomp: https://github.com/UnknownLITE/LibertyRecomp
- mw3-recomp: https://github.com/the-drk/mw3-recomp
- ps4-kit: https://github.com/the-drk/ps4-kit
- OpenOrbis PS4 Toolchain: https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain
- ioquake3-PS4 (GBAtemp thread): https://gbatemp.net/threads/ioquake3-ps4.681529/
- RPCS3 on PS4 (Notebookcheck): https://www.notebookcheck.net/The-RPCS3-emulator-is-now-available-for-the-PS4-via-an-unofficial-port.1417817.0.html
- PS4 Vulkan on Linux (Softpedia): https://linux.softpedia.com/blog/it-s-official-playstation-4-runs-vulkan-with-linux-4-10-rc2-amdgpu-pro-16-50-511589.shtml
- Gematsu, platforms: https://www.gematsu.com/2025/12/lego-batman-legacy-of-the-dark-knight-launches-may-29-2026-for-ps5-xbox-series-and-pc-later-for-switch-2
