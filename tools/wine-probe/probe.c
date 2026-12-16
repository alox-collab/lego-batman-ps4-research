/* Wine-on-PS4 probe. Our own code, no game files, no network, no CRT.
 * Build A (default):  system info, CPU features, graphics API availability. Safe.
 * Build B (-DMEMORY_TEST): allocates and touches memory in 64 MiB steps up to 6 GiB
 *   and logs after every step, so the last line shows where it stopped. May crash the app.
 * Output: probe-report.txt (or mem-report.txt) in the current folder.
 */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef unsigned long long u64; typedef void *H;
#define DLLIMPORT __declspec(dllimport) __stdcall
typedef struct { u32 len, load; u64 totalPhys, availPhys, totalPage, availPage, totalVirt, availVirt, availExt; } MEMSTAT;
typedef struct { u16 arch, res; u32 page; void *minA, *maxA; u64 mask; u32 nproc, ptype, gran; u16 level, rev; } SYSINFO;
typedef struct { u32 a; u16 b, c; u8 d[8]; } GUID_;
DLLIMPORT int GlobalMemoryStatusEx(MEMSTAT *);
DLLIMPORT void GetSystemInfo(SYSINFO *);
DLLIMPORT void *VirtualAlloc(void *, u64, u32, u32);
DLLIMPORT H CreateFileA(const char *, u32, u32, void *, u32, u32, H);
DLLIMPORT int WriteFile(H, const void *, u32, u32 *, void *);
DLLIMPORT int FlushFileBuffers(H);
DLLIMPORT H LoadLibraryA(const char *);
DLLIMPORT void *GetProcAddress(H, const char *);
DLLIMPORT int IsProcessorFeaturePresent(u32);
DLLIMPORT void ExitProcess(u32);

static H g_f;
static void put(const char *s) { u32 n = 0, w; while (s[n]) n++; WriteFile(g_f, s, n, &w, 0); }
static void flush(void) { FlushFileBuffers(g_f); }
static void putu(u64 v) { char b[24]; int i = 23; b[i] = 0; if (!v) b[--i] = '0'; while (v) { b[--i] = '0' + v % 10; v /= 10; } put(b + i); }
static void puth(u32 v) { char b[11]; b[0]='0'; b[1]='x'; for (int i = 0; i < 8; i++) { u32 d = (v >> (28 - 4*i)) & 15; b[2+i] = d < 10 ? '0'+d : 'a'+d-10; } b[10]=0; put(b); }
static void line(const char *k, u64 v) { put(k); put(": "); putu(v); put("\r\n"); }

#ifndef MEMORY_TEST
typedef int (__stdcall *D3D12Create)(void *, u32, const GUID_ *, void **);
static void api(const char *dll) {
  put(dll); put(": ");
  H m = LoadLibraryA(dll);
  put(m ? "loads\r\n" : "does NOT load\r\n");
}
int main(void) {
  g_f = CreateFileA("probe-report.txt", 0x40000000, 1, 0, 2, 0x80, 0);
  put("wine-probe report (our own test program)\r\n");
  SYSINFO si; GetSystemInfo(&si);
  line("logical processors", si.nproc); line("page size", si.page);
  line("arch (9 = x64)", si.arch);
  MEMSTAT ms; ms.len = sizeof ms; GlobalMemoryStatusEx(&ms);
  line("total physical MiB", ms.totalPhys >> 20); line("available physical MiB", ms.availPhys >> 20);
  line("total virtual MiB", ms.totalVirt >> 20); line("available virtual MiB", ms.availVirt >> 20);
  line("total page file MiB", ms.totalPage >> 20);
  put("-- CPU features (1 = reported present)\r\n");
  line("SSE4.2 (PF 38)", IsProcessorFeaturePresent(38) != 0);
  line("AVX (PF 39)", IsProcessorFeaturePresent(39) != 0);
  line("AVX2 (PF 40)", IsProcessorFeaturePresent(40) != 0);
  line("AVX512F (PF 41)", IsProcessorFeaturePresent(41) != 0);
  put("-- graphics libraries\r\n");
  api("d3d9.dll"); api("d3d11.dll"); api("dxgi.dll"); api("d3d12.dll"); api("vulkan-1.dll"); api("dxcompiler.dll");
  H d = LoadLibraryA("d3d12.dll");
  if (d) {
    D3D12Create f = (D3D12Create)GetProcAddress(d, "D3D12CreateDevice");
    if (!f) put("D3D12CreateDevice: not exported\r\n");
    else {
      GUID_ iid = { 0x189819f1, 0x1db6, 0x4b57, { 0xbe,0x54,0x18,0x21,0x33,0x9b,0x85,0xf7 } };
      u32 lv[3] = { 0xb000, 0xc000, 0xc100 };
      const char *nm[3] = { "feature level 11_0", "feature level 12_0", "feature level 12_1" };
      for (int i = 0; i < 3; i++) { put("D3D12CreateDevice check, "); put(nm[i]); put(": HRESULT "); puth((u32)f(0, lv[i], &iid, 0)); put(" (0x00000001 or 0x00000000 = supported)\r\n"); }
    }
  }
  put("done\r\n"); flush();
  return 0;
}
#else
int main(void) {
  g_f = CreateFileA("mem-report.txt", 0x40000000, 1, 0, 2, 0x80, 0);
  put("mem-probe report (our own test program)\r\n"); flush();
  const u64 chunk = 64ull << 20; u64 got = 0;
  for (int i = 0; i < 96; i++) {
    if (i % 8 == 0) { put("about to allocate beyond MiB: "); putu(got >> 20); put("\r\n"); flush(); }
    u8 *p = VirtualAlloc(0, chunk, 0x3000, 4);
    if (!p) { put("allocation FAILED at MiB: "); putu(got >> 20); put("\r\n"); break; }
    for (u64 o = 0; o < chunk; o += 4096) p[o] = 1;
    got += chunk;
  }
  put("total allocated and touched MiB: "); putu(got >> 20); put("\r\ndone\r\n"); flush();
  return 0;
}
#endif
