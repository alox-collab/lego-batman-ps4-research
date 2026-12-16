# Executable Header Review: `LEGOBatmanLotDK.exe`

- **Date:** 2026-12-15
- **Method:** Read-only parsing of the file's PE headers. The file was **not executed, modified or unpacked**, and no protection or check was bypassed.
- **Labels:** **[Confirmed]** is read directly from the file. **[Hypothesis]** is an interpretation that has not been verified.

---

## 1. Basic File Properties

| Property | Value |
|---|---|
| File size | 427,520 bytes (417.5 KB) |
| SHA-256 | `76b2ddce3392e978376dd2d4be8071b756019e2283e3e8c71b70207f335d41f1` |
| Authenticode signature | None |

## 2. PE Header

| Property | Value |
|---|---|
| Architecture | x64 (64-bit), PE32+ |
| Subsystem | Windows GUI |
| Minimum OS version in header | 6.0 (Windows Vista level) |
| Linker version | 14.38 (Microsoft Visual C++ toolchain, Visual Studio 2022 family) |
| Preferred image base | `0x140000000` |
| Entry point (RVA) | `0x23a8` |
| Security flags | ASLR, DEP, high-entropy ASLR |
| Timestamp field | 555066724, which reads as 1987-08-04 |
| Debug (PDB) path | `BootstrapPackagedGame-Win64-Shipping.pdb` |

## 3. Sections

| Name | Virtual size | Permissions | Entropy |
|---|---|---|---|
| `.text` | 0x146b0 | read, execute | 6.50 |
| `.rdata` | 0xb34e | read | 4.94 |
| `.data` | 0x1e20 | read, write | 2.07 |
| `.pdata` | 0x12d8 | read | 4.83 |
| `_RDATA` | 0x1f4 | read | 3.71 |
| `.rsrc` | 0x45a58 | read | 7.54 |
| `.reloc` | 0x69c | read | 4.96 |

No data follows the last section (no overlay).

## 4. Imported DLLs

| DLL | Functions | Notable ones |
|---|---|---|
| `KERNEL32.dll` | 81 | `CreateProcessW`, `WaitForSingleObject`, `GetExitCodeProcess`, `LoadLibraryW`, `FindResourceW`, `LoadResource` |
| `USER32.dll` | 2 | `MessageBoxW`, `wsprintfW` |
| `ADVAPI32.dll` | 3 | `RegOpenKeyExW`, `RegQueryValueExW`, `RegCloseKey` |
| `SHELL32.dll` | 1 | `ShellExecuteExW` |
| `SHLWAPI.dll` | 3 | `PathCanonicalizeW`, `PathRemoveFileSpecW`, `PathCombineW` |
| `VERSION.dll` | 3 | `GetFileVersionInfoW`, `VerQueryValueW`, `GetFileVersionInfoSizeW` |

There are no delay-loaded imports.

## 5. Findings and What They Mean

### Confirmed observations

1. **The file is a 64-bit Windows GUI program.** It cannot run natively on the PS4's own operating system. It can only run through a compatibility layer such as the one in OrbisDesk.
2. **It imports only standard Windows system DLLs.** It does **not** import `vcruntime140.dll`, `msvcp140.dll` or any other Visual C++ runtime DLL. The C runtime appears to be linked statically into the file.
   *Meaning:* copying runtime DLLs next to this exe would not change anything for this exe. This answers the suggestion made by the OrbisDesk developer.
3. **It uses `MessageBoxW`.** This fits the logs, which show a standard dialog window (class `#32770`) opening within about 80 ms before the program exits.
4. **It reads the registry** (`RegOpenKeyExW`, `RegQueryValueExW`) **and reads file version information** (`VERSION.dll`).
5. **It can start another process and wait for it** (`CreateProcessW`, `WaitForSingleObject`, `GetExitCodeProcess`), and it can launch things through the shell (`ShellExecuteExW`).
6. **The debug path is `BootstrapPackagedGame-Win64-Shipping.pdb`.**
7. **The section layout is a normal Microsoft Visual C++ layout.** There are no unusual section names, and the code section's entropy (6.50) is in the normal range for compiled code.
8. **The `.rsrc` section is large and high in entropy** (7.54, about two thirds of the file).
9. **The file has no digital signature.**

### Hypotheses (not verified)

1. **This is a small launcher ("bootstrap") program, not the game itself.** Evidence: its size (417.5 KB), its name in the debug path, and its ability to start a child process. The real game is likely a separate, larger executable that has not been reviewed.
2. **It is Unreal Engine's standard bootstrap program for packaged games.** The debug path name matches that program. If so, the game is probably built on Unreal Engine. *Update:* Epic's developer interview later confirmed that the game uses Unreal Engine 5 (see `2026-12-15-official-requirements.md`). Whether this file is Unreal's standard bootstrap program is still not verified.
3. **The dialog comes from a prerequisite check:** the program tests whether the Visual C++ 2015-2022 x64 runtime is installed, probably through the registry and/or file versions, and shows the message box if the test fails. This is consistent with items 3 and 4 above and with the logs, but the exact test is not identified in this review.
4. **The timestamp is not a real compile date.** The file contains a "reproducible build" entry in its debug data, and builds like that use a fixed or hash-based timestamp instead of the real date.
5. **The high entropy of `.rsrc` is likely compressed resources such as images or icons.** The contents were not examined.

### What this does not tell us

- It does not show which graphics API, memory size or CPU features the real game needs.
- It does not show where the file came from. The missing signature does not prove or disprove anything about its origin.
- It does not explain why the check still fails after the redistributable installer reports success. That question is still open and has been sent to the OrbisDesk developer.

## 6. Meaning for the PS4 Feasibility Research

- **[Confirmed]** The file provided is a Windows x64 program. Making it work on PS4 would require a compatibility layer, as in OrbisDesk. It is not a native option.
- **[Hypothesis]** The failing step is a prerequisite check in a launcher, not a problem with the game's graphics or engine. Passing it would only lead to the real game executable, which has not been tested or reviewed. The main feasibility questions (graphics API, memory use, CPU features) are therefore still unanswered.
- **Suggested next evidence:** the official system requirements (Phase 2) and the header information of the game's main executable.
