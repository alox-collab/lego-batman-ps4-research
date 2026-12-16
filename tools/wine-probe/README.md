# wine-probe

Two tiny Windows 64-bit test programs written for this project. They contain no game code, use no network and read no game files.

| Program | What it does | Risk |
|---|---|---|
| `wine-probe.exe` | Writes `probe-report.txt`: processors, memory the Windows layer reports, CPU features (SSE4.2, AVX, AVX2), and whether `d3d9`, `d3d11`, `dxgi`, `d3d12`, `vulkan-1` and `dxcompiler` load, plus a Direct3D 12 support check. | Low |
| `mem-probe.exe` | Writes `mem-report.txt`: allocates and touches memory in 64 MiB steps up to 6 GiB and logs before every 512 MiB, so the last line shows where it stopped. | **Medium: the app (or in the worst case the console) may crash or restart.** Run it last, with nothing important open. |

Source: `probe.c` (read it before running). Built with clang and lld, freestanding, importing only `kernel32.dll`.
Build A: `clang --target=x86_64-pc-windows-msvc -ffreestanding -fno-stack-protector -mno-stack-arg-probe -O1 -c probe.c`
Build B: add `-DMEMORY_TEST`. Link with `lld-link /subsystem:console /entry:main /nodefaultlib`.

SHA-256 of the binaries sent to the owner (2026-12-16):
- `wine-probe.exe` a4ac99d295ab722a6d2afec43f3c7ae6131f17ccd757193d59332417deb9f71f
- `mem-probe.exe` fea0f428d93db6b1b75817e34968fd08d776f992fd9671ab1927c36f3ba8c52f

The programs have been compiled but **not yet run** by anyone. Binaries are not stored in this repository.
