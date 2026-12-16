# Feasibility Report: Running the Original PC Game on PS4 (Wine and Related Paths)

- **Date:** 2026-12-16
- **Console:** original PS4, firmware 9.00, GoldHEN 2.4b18.7
- **Decision recorded:** the ps4-kit build workflow is **paused** (not deleted; all earlier documents stay as the fallback). Priority is now the most direct way to run the original game.
- **How this was made:** I read the public README pages of PCPS4, WinePS4 and OrbisDesk (stored copies dated 2026-11-11 to 2026-12-04), the ps4-kit documents, the game's public technical analyses, and this repository. I **ran nothing**.

Labels: **[Reported]** from a project's own README, not run by us. **[Observation]** from the owner's own logs earlier in this project. **[Hypothesis]** my reasoning. **[Unknown]** not stated by sources.

---

## 1. What exists (evidence)

| Project | What it is | Evidence relevant to us | Label |
|---|---|---|---|
| **PCPS4** (Skysbed) | Wine ported to PS4 (OrbisOS). Mesa RADV for Vulkan, **DXVK for Direct3D 8 to 11**, Zink for OpenGL, native launcher. 64-bit Windows games only. v0.5.1-alpha public; Steam still in development. | Tested games: Minecraft Java (about 60 FPS), SuperTuxKart, Muck, Horizon, Just Act Natural. Firmware support: **not stated**. D3D12: **not listed**. Memory limit: **not stated**. Console models: PS4 Pro mode "still being tested". License: Wine LGPL; own parts PolyForm Noncommercial. | [Reported] |
| **WinePS4** (iHaiDeeZ) | Wine 11 as a native PS4 app with desktop. Targets the **base PS4**. | **D3D12: not supported yet.** DXVK D3D8 to 11. **An app gets seven processes and about 1 GiB of memory shared across them.** Seven 1.6 GHz Jaguar cores **without AVX2**. Steam signs in and downloads; one 32-bit D3D11 game at 60 FPS. No controller input for games. | [Reported] |
| **OrbisDesk** (jl-casella) | Wine-based Windows environment, WoW64, shadPS4 fork for measuring. | Many old games reported on a physical PS4 (GTA 3, Max Payne, Quake 3, Portal, and others). Firmware: not stated. Not declared complete. | [Reported] |
| **OrbisDesk on this console** | The owner ran it earlier in this project. | Wine on this console started installers and the game's 427 KB launcher, which showed a "runtime missing" message. So a Wine-style layer **does run on this console (firmware 9.00)**. | [Observation] |
| **ps4-kit** | OpenOrbis base: RADV Vulkan, **vkd3d D3D12**, C++ runtime. Measured on a base PS4 at 9.00 (Breath of the Wild, about 20.7 FPS). | D3D12 on PS4 exists here, but not inside the Wine projects above. | [Reported] |
| **PS5 equivalents** | Headlines report heavy PC games (Cyberpunk 2077, Resident Evil 4) on a jailbroken PS5 through a similar project. | The PS5 has 16 GB and a far stronger CPU and GPU. Headline only, not opened. | [Reported] |
| **LEGO Batman, public analyses** | Lumen in use; over 10 GB video memory reported at low presets (1440p, one reviewer); minimum 16 GB RAM; Denuvo; graphics API not named. | See `docs/feasibility-evidence-and-authorization.md`. | [Reported] |

**What is missing from all of this:** no source I found lists any Unreal Engine 5 game, any Direct3D 12 game, or any game that needs more than a few GiB running on a PS4. Every tested game is small or old.

---

## 2. The three paths, assessed against the evidence

### Path 1: Direct engine and asset adaptation without the source code
- What it would mean: modifying the shipped game or replacing engine parts with our own code, or writing a renderer that reads the original assets.
- Evidence: the shipped program is protected by Denuvo, so changing or examining its code is not something this project will do. A new renderer for the original assets is a new engine (the earlier Direction C/7 analysis). No public project does this for a UE5 game. I did not search for community Unreal asset tools in this session. [Unknown]
- **Verdict:** blocked at the protection, and without it equal to a new engine. Not the lead path.

### Path 2: Windows compatibility through Wine (PCPS4, WinePS4, OrbisDesk)
- This is the only path in which the original, unmodified program is the thing that runs. It also has real evidence of working on PS4 hardware.
- Gaps shown by the evidence:
  1. **Memory:** about 1 GiB per app (WinePS4) against a 16 GB minimum. [Reported] PCPS4 does not state its limit. [Unknown] This is the first number to measure.
  2. **Graphics API:** the Wine projects list D3D8 to 11 (DXVK) and WinePS4 says D3D12 is not supported. Unreal Engine 5 on Windows normally defaults to D3D12 [Hypothesis, general knowledge, not verified for this game]. ps4-kit has vkd3d, so a join is conceivable. [Hypothesis]
  3. **CPU:** no AVX2 on the Jaguar. Whether the game needs it is unknown. [Unknown]
  4. **Protection and launcher:** Denuvo and the store client. PCPS4's Steam client is still in development and Denuvo's behaviour under Wine is not documented by these projects. [Unknown] No bypass will be attempted.
  5. **Scale:** every tested game is small or old.
- **Verdict:** the best-supported path. The evidence puts the first two gaps (memory and D3D12) as hard numbers we can measure on our console with the probes below.

### Path 3: Hybrid, preserving the game and adapting only PS4-specific components
- The only legal form of this is **Path 2 plus replaceable runtime parts**: a Wine base (PCPS4 or WinePS4), vkd3d for D3D12 from ps4-kit, and a memory strategy (for example paging to disk). The game itself is not changed.
- Changing the game's own engine components needs source or code patching, which is Path 1's blocker.
- **Verdict:** the sensible architecture for Path 2, not a separate route. It depends on the same measurements.

---

## 3. On the first milestone

Agreed: shrinking the game is not the first milestone. One correction: **16 GB is the PC's RAM requirement, not the install size,** and the memory ceiling is not an optimisation stage. If a process cannot get the memory it needs, the game does not start at all. So the first milestone has to include the number.

"A small representative part of the original game" cannot be cut out of the retail build: Unreal packages are monolithic. The smallest real units are:
1. **Launcher only** (observed earlier on this console under OrbisDesk).
2. **A UE5 program we package ourselves** (Epic's licence allows it): the closest legal stand-in for the engine. Needs someone else's PC to build.
3. **The retail game to its main menu.** This needs Denuvo and the store client to cooperate, which only the rights holder can provide.

**Revised first milestone (W1):** on this console, in a Wine-on-PS4 environment, `wine-probe.exe` and `mem-probe.exe` produce reports, giving us the real memory ceiling, CPU features and D3D12 availability. No infrastructure is needed.

## 4. Next steps

| Step | Who | Needs |
|---|---|---|
| Choose which Wine environment to test first (PCPS4 v0.5.1-alpha or WinePS4), after I read their installation notes and firmware information fully | Claude, then owner | Owner approval |
| Run `wine-probe.exe`, then `mem-probe.exe`, and send both report files | Owner | The chosen environment on the console |
| Compare the numbers against the game's published needs and decide whether Path 2 can continue | Claude | The reports |
| Contact the rights holders in parallel | Owner (Claude drafts) | None |

## 5. What stays

Nothing is deleted. The ps4-kit track and the new-game fallback are kept as documented and marked "paused" or "fallback".

## Sources

- PCPS4: https://github.com/Skysbed/PCPS4
- WinePS4: https://github.com/iHaiDeeZ/WinePS4
- OrbisDesk: https://github.com/jl-casella/OrbisDesk
- ps4-kit: https://github.com/the-drk/ps4-kit
- WCCFtech on the PS5 project (headline): https://wccftech.com/playden-jailbroken-ps5-steam-machines-cyberpunk-2077-resident-evil-4-windows-games/
