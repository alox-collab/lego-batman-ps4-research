# Engineering Assessment: What Can Be Studied, What Proves Feasibility, When Authorization Is Needed

- **Date:** 2026-12-16
- **Objective (unchanged):** run the actual LEGO Batman: Legacy of the Dark Knight on an original PS4 (firmware 9.00, GoldHEN 2.4b18.7). A new original game is a fallback only.
- **Owner's stated intent:** no piracy, no DRM bypass; buy the PC version if research shows a port is feasible; contact the rights holders and seek permission.

Labels: **[Confirmed]** stated by a source I read. **[Reported]** one source I read, not verified. **[Hypothesis]** my reasoning. This is not legal advice; laws differ by country and the owner should check theirs.

---

## 1. Evidence gathered today (public sources only)

| Finding | Label | Source |
|---|---|---|
| Unreal Engine 5; Gameplay Ability System, World Partition, customised Sequencer | [Confirmed] | Epic interview |
| Lumen is used for global lighting | [Reported] | DSOGaming analysis |
| Reflections at High and Epic use software Lumen (signed-distance-field based); lower settings use screen-space or cube maps. A Distance Field Ambient Occlusion option exists. Hardware ray tracing and Nanite are not mentioned by either analysis. | [Reported] | WCCFtech tuning guide |
| At 1440p the reviewer says the game needs 12 GB of video memory at Epic textures, and **more than 10 GB at High, Medium and Low** | [Reported, one reviewer] | WCCFtech |
| Shader (PSO) compilation is incomplete and the game has traversal stutters | [Reported] | WCCFtech, DSOGaming |
| The reviewer suspects the CPU's memory subsystem (cache, RAM latency and bandwidth) as the CPU limit | [Reported, opinion] | WCCFtech |
| Texture setting is "mostly a VRAM management lever"; streaming distance mostly costs CPU; an SSD is required | [Reported] | WCCFtech |
| The graphics API is not named by either analysis | Unknown | |
| Denuvo Anti-Tamper on PC; also sold on Epic Games Store | [Confirmed] / [Reported] | Steam page, OpenCritic |
| PC minimum: 16 GB RAM, 4 GB GPU class, i5-10600K class CPU | [Confirmed] | Steam page |
| PS4 (original): 8 GB GDDR5 shared by CPU, GPU and the system | [Confirmed] | PlayStation specs |

**What this evidence says, objectively:** the game's lowest quality presets still reportedly use more graphics memory than the whole PS4 contains (8 GB shared, part reserved for the system). Those numbers are for a desktop at 1440p with upscaling choices that change them, and they come from one reviewer, so they are not exact. They still show that the gap is not marginal. The gap would have to be closed by changing the content (smaller textures and meshes, lighting without Lumen, a different streaming setup), not by a translation layer alone. Content changes of that kind are made from the project's source and tools, which only the developer has.

---

## 2. Your five questions

### Q1. What can be studied from public information?

| Topic | Source | Possible? | Legal? | Authorization needed? |
|---|---|---|---|---|
| Engine and feature use | Developer interviews, reviews, store pages | Yes | Yes | No |
| Memory and performance needs | Published reviews and benchmarks | Yes | Yes | No |
| Required GPU feature level | Requirements, reviews | Partly (the API is not named yet) | Yes | No |
| Launcher program (the small exe) headers | The owner's file, read-only metadata | Done | Reading public metadata of a lawfully held file; the owner's copy is not a legitimate purchase, so no further use | No (but not for the current copy) |
| Unreal Engine's own formats and behaviour | Epic's documentation, open community tools for Unreal data | Yes | Yes for public docs | No |
| PS4 limits (CPU, memory, Vulkan) | ps4-kit measurements, our own tests | Yes | Yes | No |

### Q2. What can be learned from the game's files, metadata and dependencies without bypassing anything?

Everything below needs a **legitimately purchased copy** and is done on the owner's own machine, never redistributed:
- **File layout and sizes:** which archive files exist, their sizes and names. Plain directory listing. Permitted.
- **Dependencies of the launcher:** the Windows libraries it needs (done for the current launcher).
- **Texture and model formats:** Unreal data is usually packed and often encrypted. Reading encrypted data requires keys held inside the protected program. **Extracting those keys would bypass protection; not done here.** If the data is unencrypted, public tools for standard Unreal formats could read it. Whether it is encrypted is unknown. [Hypothesis]
- **Protected game code (Denuvo):** not examined.

Honest value: format study tells us what the data looks like. It does not make that data fit in PS4 memory, and it is only needed if the project builds its own renderer for the original data.

### Q3. Which problems can be solved before cooperation from the developers?

Only **engine-level** problems, not game-level ones:
1. A Windows-program layer on PS4 (loader, system calls, threads, memory). Testable with programs we write.
2. D3D12 or Vulkan translation on PS4 (ps4-kit reports this exists; to be tested on your console).
3. **A layer test with a real Unreal Engine 5 program that we make ourselves.** Unreal Engine is free to use under Epic's licence. A small packaged UE5 test project (Lumen off and then on) runs through the layer. This is the most informative pre-cooperation experiment, because LEGO Batman is a UE5 game. It needs a PC that can run the UE5 editor (16 GB RAM or more). The owner's current laptop cannot, so this requires someone else's PC or a community volunteer. I do not recommend purchases.
4. Memory behaviour on the PS4: the real ceiling, and paging to the hard disk.

What cannot be solved without the developer: Denuvo and launcher compatibility, content reduction (textures, meshes, lighting), shader work for the PS4's GPU generation, rebuilding the game for the PS4. [Hypothesis, supported by section 1]

### Q4. Evidence that would show a port is technically realistic, not theoretical

All of the following, each recorded in the repository:
1. **E1.** Our own Windows test program runs through the layer on the owner's console (G4).
2. **E2.** Measured usable memory on the console, with the number written down (G3).
3. **E3.** A UE5 test program we package ourselves starts on the console through the layer and renders a frame (new gate G6b below).
4. **E4.** That UE5 program holds 30 FPS at low settings (Lumen off) inside the memory measured in E2.
5. **E5.** A published, sourced figure for the retail game's working set (RAM and VRAM) at its lowest settings, from reviews or from a PC measurement, compared against E2.
6. **E6.** Written confirmation from the rights holder that a build without Denuvo or store-launcher dependencies can be supplied for the port. Without E6 the retail build cannot start on a PS4, and this project will not attempt a bypass.

A shortfall in any one of E1 to E5 is a recorded negative result. E6 can only come from the rights holder.

### Q5. When do purchase and contact become necessary?

| Step | Trigger | Why |
|---|---|---|
| **Contact rights holders (TT Games, Warner Bros. Games)** | **Now to soon, in parallel with E1–E3, not after.** | Only they can provide a build without Denuvo, console engine code, content tools and permission. Our technical work cannot replace those, so waiting until everything is proven only delays the one answer that decides the project. A PS4 version is not announced and may not interest them, which should be expected. |
| **Purchase the PC game** | When a file-level study of the owner's own copy has a defined question that public information cannot answer, or when a capable PC is available for measurement. | A purchase buys the right to use a copy. It does not provide Denuvo compatibility on PS4 and, on the owner's current laptop, the game cannot run (it needs Windows 11, 16 GB RAM). |
| **Sony developer programme** | Before any authorised PS4 build. Availability for this console generation should be checked with Sony. | Official PS4 builds need Sony's tools and approval. |

---

## 3. Possible, permitted, authorized

| Activity | Technically possible | Legally permitted (owner to check local law) | Needs explicit authorization |
|---|---|---|---|
| Studying public documentation | Yes | Yes | No |
| Running our own Windows test programs on PS4 | Yes (experiment) | Yes | No |
| UE5 test project we build ourselves | Yes | Yes (Epic licence) | No |
| Listing files and reading unencrypted metadata of a purchased copy | Yes | Generally yes | No |
| Decrypting game data with keys extracted from the protected program | Yes in principle | Not permitted here | Yes |
| Examining or patching Denuvo-protected code | Not by us | Not permitted here | Yes |
| Running the retail game on PS4 | Not without a bypass or a supplied build | No | Yes (rights holder) |
| Releasing a PS4 build of the game | Not for individuals | No | Yes (rights holder and Sony) |

---

## 4. Honest conclusion

- **Not dismissed:** the engine-level research (E1–E4) is real, testable and useful.
- **The main finding:** the retail game's published requirements already exceed the PS4 by a wide margin, and the one problem that no research can solve without the rights holder is the protection and launcher. A port that is "technically realistic" would end up as a developer-supplied rebuild with reduced content. For that, our reverse engineering of the shipped game adds little, because the developer has the source. What would add value is a documented, working layer or runtime, and a credible request.
- **Recommendation:** continue E1–E4 (they are the same as the fallback's early steps), start contact now, and buy the game only when a defined question needs the files.

## Sources

- WCCFtech tuning guide: https://wccftech.com/how-to/lego-batman-legacy-of-the-dark-knight-pc-performance-analysis-tuning-guide-how-to-get-best-experience-on-pc/
- DSOGaming analysis: https://dsogaming.com/pc-performance-analyses/lego-batman-legacy-of-the-dark-knight-pc-performance-analysis/
- OpenCritic on Denuvo: https://opencritic.com/news/30950/hefty-pc-requirements-are-only-the-beginning-as-lego-batman-quietly-adds-denuvo-drm
- Epic interview: https://www.unrealengine.com/developer-interviews/tt-games-brings-gotham-city-to-life-in-lego-batman-legacy-of-the-dark-knight
- PlayStation tech specs: https://playstation.com/en-us/ps4/tech-specs
