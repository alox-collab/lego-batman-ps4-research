# Primary Research Plan: The Original Game on an Original PS4

- **Date:** 2026-12-16
- **Primary objective (owner's clarification):** run the actual LEGO Batman: Legacy of the Dark Knight on an original ("FAT") PS4, firmware 9.00, GoldHEN. A new LEGO-style game is a fallback only.
- **Role of Claude:** engineering and analysis partner. Claude reads and writes code and documents and analyses logs and public technical data. Claude cannot run the game, cannot touch the console and works only with what the owner sends.

Labels: **[Confirmed]** stated by a source I read. **[Reported]** from a headline, doc or article I did not verify or run. **[Hypothesis]** my reasoning. **[Estimate]** my judgement. This is not legal advice; laws differ by country and the owner should check theirs.

**Honest summary:** nothing here is ruled out because it is hard. Two things are ruled out because of rules this project keeps: no bypassing of Denuvo or any other protection, and no analysis of copies that were not legitimately obtained. Everything else is a gated experiment with a measurable result.

---

## 1. Facts that shape the plan

| Fact | Label |
|---|---|
| Unreal Engine 5, built by TT Games; no version stated | [Confirmed] (Epic interview) |
| The PC build uses Denuvo Anti-Tamper | [Confirmed] (Steam page; also reported by OpenCritic, Instant Gaming, Player.One) |
| It is sold on Steam and the Epic Games Store (Green Man Gaming sells keys). I found no DRM-free edition. | [Reported] |
| Headlines say the PC requirements need frame generation to reach 30 FPS | [Reported] (WCCFtech, TweakTown; not opened) |
| Minimum PC: 16 GB RAM, 4 GB GPU class, i5-10600K class CPU | [Confirmed] |
| PS4: 8 GB shared memory, 1.6 GHz Jaguar CPU on the original model | [Confirmed] / [Reported] |
| Switch 2 version announced for later; no PS4 version | [Reported] (Gematsu) |
| The copy the owner currently has is not a legitimate purchase. This project does not analyse it, run it or help modify it. | Project rule |

---

## 2. The seven activities, separated

| # | Activity | What it means | Legal and rule position | Possible here? | Main blocker | Estimate of useful result |
|---|---|---|---|---|---|---|
| 1 | **Decompilation** | Turning the game's compiled code into readable code | Protected code cannot be examined without removing Denuvo, which this project will not do. Public metadata only (done: launcher header review). | Only the small launcher | Denuvo; and a decompiled UE5 game cannot be rebuilt into a working program anyway | **1–2%** for useful game-code results |
| 2 | **Recompilation** | Re-targeting code to another CPU or OS | Same restriction as 1. The CPU (x86-64) is already the same, so the problem is the operating system, not the CPU. | No | Needs the unprotected code first | **under 1%** |
| 3 | **File-format reverse engineering** | Understanding how textures, models, audio and levels are stored | Generally the most accepted type of study, done on files you own for interoperability, never redistributed. Retail Unreal data is normally encrypted; extracting keys from the protected game is a bypass and is not done here. | Only after a legitimate copy exists, and only for formats documented publicly | Encryption; and the data is built for current-generation GPUs | **10%** that a small piece (one character model) is readable |
| 4 | **Modifying the game files** | Changing the shipped data or code | Allowed only without breaking protection or redistributing. | Marginal | Little value without a loader on PS4 | **under 2%** |
| 5 | **Replacing incompatible engine parts** | Swapping the renderer or platform layer | Normally needs source code. Without it, it needs binary patching of protected code. | No | No source; Denuvo | **under 1%** |
| 6 | **Compatibility layer** | A "Wine-like" layer that loads the original Windows program and supplies Windows and DirectX services on PS4 | Fine as software; it must run the unmodified game, so Denuvo's checks and the Steam or Epic launcher must also work, which I cannot see how to satisfy on a PS4. [Hypothesis] | A tiny test program: yes, as an experiment | Denuvo and launcher dependencies; 16 GB vs 8 GB RAM; Jaguar speed | **under 0.5%** for the real game; about 15% for a small self-built Windows test program |
| 7 | **Native PS4 executable using original components** | A new PS4 program that loads converted data from the owner's own copy, like mw3-recomp's pattern | The mw3-recomp model (own files, no redistribution) is the accepted pattern. Needs activities 3 and a legitimate copy. | Possibly a model or scene viewer | The data is made for hardware far beyond the PS4; a renderer for it is new work | **3–5%** for a viewer of one original model; **under 1%** for the playable game |

---

## 3. Why the compatibility layer is the only route that "keeps the game as it is"

The real game is a big Windows program. Running it unchanged means supplying everything it expects: Windows system calls, DirectX 12, threads, memory, the store launcher and Denuvo's checks. ps4-kit already reports D3D12 on Vulkan and a C++ runtime, which solves one piece. The remaining pieces are:

1. **A loader and Windows-API layer** for a very large program. This is a Wine-sized job. [Estimate]
2. **Denuvo and launcher.** [Hypothesis] Denuvo normally needs the store client running. A PS4 cannot run it. Without a bypass, which this project will not attempt, the retail build cannot start there.
3. **Memory.** The minimum is 16 GB of PC RAM. The PS4 has 8 GB in total, and games get less than that. Paging to the hard disk is possible in theory and would be extremely slow. [Hypothesis]
4. **GPU features.** PS4's GPU generation (GCN 1.1) with Mesa Vulkan may not provide what a UE5 D3D12 renderer needs. Not checked.

**Update 2026-12-17:** the Steam Deck result (`reports/2026-12-17-steam-deck-proton-evidence.md`) shows Denuvo does not by itself stop the game under a Wine-based layer when a working Steam client runs inside it, so item 2 becomes "does the Steam client work inside a PS4 Wine environment". No bypass will be attempted.

Everything is blocked at item 2 regardless of the work on items 1, 3 and 4. I will say this plainly rather than hide it, and I will keep looking for a legal route: for example, a DRM-free edition appearing, or the rights holders releasing a build.

---

## 4. Gated experiments (each one has a measurable pass or fail)

| Gate | Experiment | Evidence | Needs | Estimate |
|---|---|---|---|---|
| **G0** | Legitimate copy of the game exists (bought by the owner) | Store receipt, kept private | Owner decision | owner's choice |
| **G1** | M0 to M2 from the earlier roadmap: console facts, ps4-kit tests, Vulkan picture on the FAT | Logs, video | Console, browser | 55–65% |
| **G2** | **Vulkan capability report on the FAT**: which Vulkan version, extensions and limits the console's driver reports | Text report from a test package | G1 | 50% |
| **G3** | **Memory ceiling test**: how much memory a program can really use on the FAT | Log | G1 | 50% |
| **G4** | **Windows test program on PS4**: a trivial console program compiled by us for Windows, loaded by a small PE loader with a few emulated Windows functions | Program prints its result on the PS4 | G1; weeks of work | 15% |
| **G5** | **D3D12 triangle through the Windows layer on PS4** | Video | G4 | 10% |
| **G6** | **Correction:** the earlier G6 (measuring the game on the owner's PC) cannot be done on the HP 2540p, which cannot run the game. Until a capable PC is available, G6 is a sourced collection of public measurements (see `docs/feasibility-evidence-and-authorization.md`). | Document | none | 90% |
| **G6b** | **UE5 test program we package ourselves** (Epic licence), run through the Windows layer on the PS4 | Video, log | G4, a PC that can run the UE5 editor (someone else's) | 5% |
| **G7** | **Decision point:** compare G2, G3 and G6. If the gap (RAM, GPU features) can be closed on paper, continue with G4 and G5. If not, record that closing it needs a different approach, such as G8. | A short report | G2, G3, G6 | n/a |
| **G8** | **Original-data viewer** (activity 7): one original model, converted on the owner's machine from their own copy, displayed on the PS4 | Video | G0, a legal format study | 3–5% |

Failures are recorded as results and the next experiment is chosen from them. Nothing is dropped only because it is difficult. Dropping happens only when a measurement shows a gate cannot be passed.

---

## 5. How Claude is used (honestly)

| Task | Claude can do it | Limits |
|---|---|---|
| Read and explain logs, public file headers, public documentation | Yes | Only what the owner sends |
| Write loaders, shims, test programs, build workflows | Yes, tested only when the owner runs them | Cannot run PS4 code; this sandbox has no network installs |
| Review community projects' source code (ps4-kit, mw3-recomp, Peanuts Native) | Yes | Large repos are read in parts |
| Analyse a large game binary | Only small components, with a decompiler run by the owner | Cannot be done for the protected binary under this project's rules |
| Automate repetitive porting work | Yes, as scripts the owner runs | Each result must be verified on the console |

---

## 6. Rules

- Only legitimately obtained files are analysed. The current copy is not analysed.
- No bypassing of Denuvo, licence checks or other protection. No help with cracks, key extraction or unpacking.
- No redistribution of game code, data or assets. Public repositories contain our own code and written findings only.
- Community code is used within its licence (MIT permissive; GPL copyleft).
- Each claim in the repository carries a label.

## 7. Fallback

The original-content LEGO-style game on ps4-kit (Direction C in `docs/roadmap-probabilities-and-tasks.md`) is a fallback and a learning vehicle only. G1 to G3 serve both plans, so no effort is wasted.

## Sources

- OpenCritic on Denuvo: https://opencritic.com/news/30950/hefty-pc-requirements-are-only-the-beginning-as-lego-batman-quietly-adds-denuvo-drm
- Epic Games Store page: https://store.epicgames.com/p/lego-batman-legacy-of-the-dark-knight-c82b6b
- WCCFtech, frame generation headline: https://wccftech.com/lego-batman-legacy-dark-knight-framegen-30fps/
- TweakTown, requirements: https://www.tweaktown.com/news/111442/lego-batmans-pc-requirements-say-youll-need-frame-generation-to-hit-30-fps/index.html
- ps4-kit: https://github.com/the-drk/ps4-kit
- mw3-recomp: https://github.com/the-drk/mw3-recomp
