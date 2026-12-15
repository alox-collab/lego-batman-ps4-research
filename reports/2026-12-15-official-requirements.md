# Official Game Information and PC Requirements (Phase 2)

- **Date:** 2026-12-15
- **Purpose:** Collect publicly documented information about the game, to compare with PS4 hardware.
- **Labels:** **[Confirmed]** is stated by an official or primary source I could read. **[Reported]** comes from news sites that cite the publisher. **[Hypothesis]** is an interpretation that has not been verified.

---

## 1. Game and Platforms

| Item | Finding | Label |
|---|---|---|
| Developer | TT Games | [Confirmed] (Steam page) |
| Publisher | Warner Bros. Games | [Confirmed] (Steam page) |
| Launch platforms | PS5, Xbox Series X\|S and PC (Steam and Epic Games Store); a Switch 2 version later | [Reported] (Gematsu, citing the announcement) |
| PS4 or Xbox One version | Not mentioned in any source I read | [Observation] (absence of evidence, not proof) |
| Release date | Gematsu reports 29 May 2026 (72-hour early access for the Deluxe Edition from 26 May). The Steam page lists 22 May 2026. These dates differ and were not reconciled. | [Reported], conflicting |
| Game engine | Unreal Engine 5, version not stated (Epic's developer interview and Creative Bloq; neither names Nanite or Lumen) | [Confirmed] |
| Copy protection | The Steam page says the game uses Denuvo Anti-Tamper third-party DRM | [Confirmed] (Steam page) |

## 2. PC System Requirements

**Steam store page** (stored copy retrieved 2026-12-03). It lists two tiers and no DirectX version:

| | Minimum | Recommended |
|---|---|---|
| OS | Windows 11 (64-bit) | Windows 11 (64-bit) |
| CPU | Intel Core i5-10600K or AMD Ryzen 5 1600 | Intel Core i7-12700 or AMD Ryzen 7 5800X |
| RAM | 16 GB | 16 GB |
| GPU | NVIDIA GTX 960 (4 GB), AMD RX 6400 (4 GB) or Intel Arc A580 (8 GB) | NVIDIA RTX 2070 SUPER (8 GB), AMD RX 6650 XT (8 GB) or Intel Arc B580 (12 GB) |
| Storage | 50 GB | 50 GB |

**[Reported]** (Insider Gaming and Gfinity Esports, citing TT Games' announcement in late April / early May 2026) adds a third **4K tier**: Windows 11, Intel Core i7-14700K or AMD Ryzen 7 9700X, 24 GB RAM, NVIDIA RTX 4070 (12 GB) or AMD RX 9070 XT (16 GB), 50 GB. The performance targets stated for the tiers are 1080p low at 30 FPS (minimum, with FSR or XeSS Balanced and frame generation on), 1440p medium at 60 FPS (recommended) and 2160p at 60 FPS (4K), with upscaling and frame generation on.

**Differences between sources (not resolved):**
- Gfinity prints the 4K AMD card as "RX 7070 XT". Insider Gaming prints "RX 9070 XT". This is most likely a typo in one source.
- Gfinity says all tiers need an SSD. Insider Gaming says only the Recommended and 4K tiers do.
- A Steam news post dated 13 February 2026 says the recommended RAM was lowered from 32 GB to 16 GB and that the specs were not final at that time.

## 3. Observations From the Owner's Test Setup

- **[Observation]** OrbisDesk overlay and log (see `2026-12-15-feasibility-note.md`): the overlay showed 6,144 MB of RAM and 2,560 MB of VRAM, and the log reports about 5.2 GB of memory available to the program.
- **[Observation]** The log reports the graphics device as "AMD Liverpool (PS4)" with Vulkan 1.3 support through the RADV driver.
- **[Observation]** The research environment in `PROJECT_STATUS.md` is Windows 10. The official requirements list Windows 11.
- **[Observation]** The installed game folder contains `Engine`, `LEGOBatmanLotDK` and `LEGOBatmanLotDK.exe`. A folder (the screenshot does not say which) contains `Binaries`, `Content`, `Plugins` and `Programs`.
- **[Observation]** This layout, together with the debug path in the launcher (`BootstrapPackagedGame-Win64-Shipping.pdb`, see `2026-12-15-exe-header-review.md`), matches an Unreal Engine packaged game. The engine was later confirmed as Unreal Engine 5 by Epic's developer interview (see section 1).

## 4. Comparison With PS4 Hardware

PS4 hardware figures below are widely documented general knowledge and have **not** been checked against a source in this project. They should be verified before they are quoted.

| Item | Official game minimum | PS4 (general knowledge) | Seen in the OrbisDesk test |
|---|---|---|---|
| RAM | 16 GB | 8 GB shared by CPU and GPU | about 5.2 GB available to the program |
| GPU memory | 4 GB (GTX 960 class) | shared with the 8 GB above | overlay showed 2,560 MB |
| CPU | Core i5-10600K or Ryzen 5 1600 class | 8-core AMD Jaguar, low clock speed | not measured |
| OS | Windows 11 | PS4 system software | Wine-based layer |

- **[Hypothesis]** The PS4 and the memory visible to the program are far below the stated minimum, especially in RAM. Even if the launcher's runtime check is passed, the game itself may not run, or may run badly.
- **[Hypothesis]** The game's DRM may add another obstacle under a compatibility layer. This has not been tested or researched.
- **[Hypothesis]** Since no PS4 version has been announced, a native PS4 build would be an unofficial effort without publisher support.

## 5. What Is Still Unknown

1. The exact Unreal Engine 5 version, and the graphics API (DirectX 11 or 12, or other) and shader model the game requires. Neither the Steam page nor the news articles say.
2. Whether the minimum requirements reflect real measured needs or only a target.
3. Which release date is correct.
4. How the DRM behaves under a compatibility layer.

## Sources

- Steam store page: https://store.steampowered.com/app/2215200/LEGO_Batman_Legacy_of_the_Dark_Knight/
- Steam news post (13 February 2026): https://store.steampowered.com/news/app/2215200/view/509605417596223740
- Insider Gaming, updated PC requirements: https://insider-gaming.com/lego-batman-legacy-of-the-dark-updated-pc-system-requirements-revealed/
- Gfinity Esports, PC requirements: https://www.gfinityesports.com/article/lego-batman-legacy-of-the-dark-knight-official-pc-system-requirements-revealed
- Gematsu, platforms and release date: https://www.gematsu.com/2025/12/lego-batman-legacy-of-the-dark-knight-launches-may-29-2026-for-ps5-xbox-series-and-pc-later-for-switch-2
