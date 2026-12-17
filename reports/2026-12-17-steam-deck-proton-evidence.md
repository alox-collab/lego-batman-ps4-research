# Evidence: LEGO Batman Runs on Linux Through Proton (Steam Deck)

- **Date:** 2026-12-17
- **Project:** A (LEGO Batman). This report belongs to this repository only.
- **Source:** one public review page (Steam Deck HQ), read in full. I opened no other page. Nothing was run by us.

Labels: **[Reported]** from the review, not verified. **[General knowledge]** common knowledge I did not verify in this session. **[Hypothesis]** my reasoning. **[Unknown]** not stated.

## 1. What the source says

| Item | Value | Label |
|---|---|---|
| Steam Deck status | "Deck Verified"; ProtonDB rating Platinum | [Reported] |
| Settings tested | All quality settings lowest, FSR upscaling at Balanced, frame generation off, 30 FPS limit | [Reported] |
| Result | Largely holds 30 FPS, including combat; open-world driving dips to the mid-20s | [Reported] |
| Proton version | No forced version (the default) | [Reported] |
| Graphics API, memory use, shader stutter | **Not stated** | [Unknown] |
| Edition tested | The Steam PC version | [Reported] |

## 2. What this changes

1. **The Windows game runs through a Wine-based layer on Linux, at its lowest settings, at about 30 FPS.** Proton is Wine plus a Direct3D to Vulkan translation. If the game uses Direct3D 12, which the page does not say, the translation is vkd3d-proton. [Hypothesis] This is the same kind of path that ps4-kit reports for the PS4 (vkd3d on Mesa RADV).
2. **Correction to an earlier statement.** `docs/original-game-research-plan.md` said Denuvo's checks and the store client "cannot" be satisfied on a PS4 without a bypass. The Deck result shows Denuvo does not by itself stop the retail game from running under a Wine-based layer, as long as a working Steam client is running in that environment. The open question moves to **whether the Steam client works inside a PS4 Wine environment** (WinePS4 reports Steam signs in and downloads [Reported]; it has not been tested with this game). This project still will not bypass Denuvo or use Steam emulators.
3. **A real lowest-settings path exists.** The game defaults to Low on the Deck, so a Low-settings memory figure can be measured from a legitimate copy on a capable PC or Deck. That is the number we need to compare with the PS4.

## 3. The gap, side by side

| | Steam Deck (works) | Original PS4 (target) |
|---|---|---|
| CPU | 4 Zen 2 cores, 8 threads, much faster per core [General knowledge] | 8 Jaguar cores at about 1.6 GHz (7 available to apps in GTA IV logs) |
| Memory | 16 GB shared [General knowledge] | 8 GB shared; one overlay in the owner's GTA IV logs shows about 6 GB RAM and 2.5 GB VRAM visible to the app [Reported, one screenshot] |
| GPU | RDNA 2, about 1.6 TFLOPS [General knowledge] | GCN 1.1, about 1.84 TFLOPS; the runtime reports Vulkan 1.3 on RADV ORBIS in the owner's GTA IV log [Reported] |
| Layer | Proton (Wine + DXVK + vkd3d-proton) | WinePS4 / OrbisDesk: about 1 GiB per app and no Direct3D 12 (WinePS4 README) [Reported] |

The GPU raw power is similar. The CPU, the memory and the Wine layer are not.

## 4. Questions this leaves, in order

1. How much RAM and video memory does the game use at Low settings? (Needs a legitimate copy on a capable machine, or a published measurement.)
2. Does the PS4's Vulkan driver provide what vkd3d-proton needs? (Needs a Vulkan capability probe on the console. Not written yet.)
3. Can the Steam client run in a PS4 Wine environment well enough for the game's start-up check?
4. How many processes and file handles does the game use at start-up (WinePS4 allows seven processes; GTA IV hit a file-handle limit)?

## Sources

- Steam Deck HQ review: https://steamdeckhq.com/game-reviews/lego-batman-legacy-of-the-dark-knight/
- Epic interview (engine): https://www.unrealengine.com/developer-interviews/tt-games-brings-gotham-city-to-life-in-lego-batman-legacy-of-the-dark-knight
