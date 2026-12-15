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
| Development machine | HP 2540p, Windows 10, 6 GB RAM; no hardware purchase planned | Owner statement |

---

## 2. The Three Directions

### A. Native PS4 port (official style)

- **What it needs:** the game's source code and project content (held by TT Games / Warner Bros. Games), an Unreal Engine 5 build with PS4 platform support, approved PS4 developer status, and Sony's development SDK.
- **[Confirmed]** Unreal Engine 5 lists PS4 among its operating systems (Wikipedia infobox), and Epic keeps PS4 development documentation. That documentation is available only to developers with approved PS4 developer status who have accepted a console NDA (Epic documentation page). The engine's console code is not in the public repository.
- **[Hypothesis, from background knowledge, not checked in this session]** Unreal Engine 5's headline features Nanite and Lumen are not available on PS4-class hardware, so a game built around them would need content rework. TT Games' article does not say whether this game uses them.
- **Biggest blocker: access.** Source code, console engine code and the Sony SDK are not obtainable by an individual.
- **Verdict:** the only path that could produce the real game, and it is closed to us.

### B. Alternative execution environment

- **Idea:** run the PC build under a different runtime on the PS4, for example Linux on the PS4 with a Windows-compatibility layer and a DirectX-to-Vulkan translator.
- **[Reported]** Vulkan on Linux on a PS4 was demonstrated in January 2017 (Linux 4.10 RC2, AMDGPU-PRO 16.50), after working around old GPU firmware (Softpedia). Which firmware versions allow this today was not checked.
- **[Reported]** A PS5 running Linux has been shown running a PC game (headline from TechSpot; the article was not opened). That is a much stronger machine and does not carry over to the PS4.
- **Biggest blocker: hardware capacity.** 8 GB shared memory against a 16 GB RAM plus 4 GB graphics-memory minimum, and a low-clock Jaguar CPU (about 1.6 GHz per Notebookcheck) against a desktop i5-10600K-class minimum. A translation layer adds overhead on top of that.
- **Also:** the PC build carries anti-tamper protection. This project does not work on bypassing it.
- **Verdict:** technically credible as a concept, but the performance and memory gap is far too large for this game.

### C. Independent implementation, using the PC version only as reference

- **What can be used as reference:** public information (official requirements, interviews, trailers), and behaviour observed in a legitimately purchased copy, for personal study. Game data and code are copyrighted and cannot be redistributed or built into a public project.
- **What needs a new implementation:** the renderer for the PS4 GPU, audio, input, file system, physics, animation, gameplay rules, level streaming, UI and saves. In other words, a new engine and a new game that imitates the original.
- **What is lost without the source code:** readable gameplay logic (only compiled code exists), the editor-side Blueprint graphs and level setups (shipped only in cooked form), shader source (only compiled shaders), and any way to rebuild, patch or optimise the original. Assets are in formats built for current-generation rendering.
- **Biggest blocker: scale.** Rebuilding a modern UE5 game is a multi-year studio effort. A second blocker is that the OpenOrbis project page lists finished GPU rendering as a future release, so the graphics path has to be tested first.
- **Verdict:** the only direction fully in our hands. It will produce a new native PS4 program, not the original game.

---

## 3. How the Comparison Projects Differ

| Project | What it is | How it works | Why it does not transfer directly |
|---|---|---|---|
| XenonRecomp / Unleashed Recompiled | Xbox 360 game to PC | Static recompilation: converts the game's PowerPC executable into C++, then compiles it for the PC. It provides no runtime; shaders go through a separate tool; each game needs hand work on function boundaries and jump tables. | Our executable is already x86-64, so there is no CPU translation step to do. The hard parts are the operating system, the graphics API and the size of the game. It also moves a small, old game up to a stronger machine; we would move a large modern game down to a weaker one. |
| Liberty Recompiled (LibertyRecomp) | GTA IV Xbox 360 to PC, using the same tools | Early development; the README says it is not meant for public use. The user supplies their own legal copy of the game files, and no assets are distributed. | Shows the pattern (tooling plus user-supplied game files) and shows that even one older game is a long project. |
| MW3 PS4 community projects | Not identified | I could not find a verifiable MW3 PS4 community project. Please send a link and I will study it. | Unknown |
| OpenOrbis toolchain and ioquake3-PS4 | Toolchain for building PS4 homebrew from source; a port of the open-source Quake III engine | Native port made possible because the engine's source code is available; the user supplies the game data (forum post by the author). | Shows what a native port looks like when the source exists. We do not have the source. |
| RPCS3 PS4 port (unofficial) | PS3 emulator ported to PS4 | Early stage: boots the PS3 firmware but runs no games. The article says the PS4 is weak for this job. | A caution about running heavy software on PS4 hardware. |

---

## 4. Recommendation

**Strongest direction: C, built from the bottom and measured first.** Build a small native PS4 runtime with OpenOrbis, measure what the console really gives a native program (memory, CPU speed, graphics path), and then decide how much of a LEGO-style game can fit. The PC game is a design reference only.

**Alternatives:** A (needs rights-holder and Sony access, so it is pursued only if that access appears) and B (not pursued; capacity gap).

### Smallest experiment on the current laptop

Install the OpenOrbis PS4 Toolchain on the HP 2540p (Windows installer; the project page says the package tools need the .NET Core 3.0 runtime), build the `hello_world` sample, and install it on the console. A 6 GB laptop is enough for this.

### First milestone (M1): a measured native PS4 baseline

Pass only if all of this exists as evidence:
1. **M1a:** a `hello_world` package built on the laptop launches on the console and writes a log file with the console's firmware version.
2. **M1b:** a program that shows a solid colour and a moving rectangle and reacts to the controller (video recording).
3. **M1c:** a log of how much memory the program can allocate before failure, and a timed CPU loop.

The result is a short report in `reports/` with the log files and the recording. It gives the real PS4 budget to compare against the game's requirements.

### What we need before attempting an actual game build

| Need | Why |
|---|---|
| Console model, firmware version and how homebrew is installed | Decides which toolchain and loader can be used |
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
- OpenOrbis PS4 Toolchain: https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain
- ioquake3-PS4 (GBAtemp thread): https://gbatemp.net/threads/ioquake3-ps4.681529/
- RPCS3 on PS4 (Notebookcheck): https://www.notebookcheck.net/The-RPCS3-emulator-is-now-available-for-the-PS4-via-an-unofficial-port.1417817.0.html
- PS4 Vulkan on Linux (Softpedia): https://linux.softpedia.com/blog/it-s-official-playstation-4-runs-vulkan-with-linux-4-10-rc2-amdgpu-pro-16-50-511589.shtml
- Gematsu, platforms: https://www.gematsu.com/2025/12/lego-batman-legacy-of-the-dark-knight-launches-may-29-2026-for-ps5-xbox-series-and-pc-later-for-switch-2
