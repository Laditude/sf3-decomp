/* CD read test, run inside the game in Mednafen: called once from the master's frame-wait loop
 * (gbr@972). Issues reads like SF3X build 8's sprite preload and records what happened. */
typedef unsigned int u32; typedef unsigned char u8;
#define LOAD_SYNC ((void (*)(int, u32, u32, u32))0x06012510)
#define WAIT_FRAMES ((void (*)(int))0x060111C0)
#define FH ((volatile u32 *)0x060237E4)
#define RES ((volatile u32 *)0x02790000)
#define CFG ((volatile u32 *)0x02790800)   /* [0] mode, [1] n, then n x (file, off, size) */
static volatile u32 *handle(int file)
{
    int i;
    for (i = 0; i < 8; i++) if (FH[i * 3] == (u32)file && FH[i * 3 + 2]) return (volatile u32 *)FH[i * 3 + 2];
    return 0;
}
static int wait_idle(int file, int frames)
{
    volatile u32 *h = handle(file);
    int n = 0;
    while (h && h[1] && n < frames) {
        if (*(volatile u8 *)0x06021971 != 0xFF) WAIT_FRAMES(1); else { volatile int k; for (k = 0; k < 20000; k++); }
        n++;
    }
    return n;
}
void cdtest(void)
{
    u32 i, n = CFG[1], dst = CFG[63] ? CFG[63] : 0x060B1000;
    *(volatile u32 *)0x060FFFCC = 0x06004440;          /* run once */
    RES[0] = 0x11110000;
    for (i = 0; i < n; i++) {
        int file = CFG[2 + 3 * i];
        volatile u32 *h = handle(file);
        RES[4 + 4 * i] = h ? h[1] : 0xEEEE;            /* GFS status of the file's handle before */
        RES[5 + 4 * i] = CFG[0] == 1 ? wait_idle(file, 300) : 0;
        if (CFG[0] > 1) ((void (*)(int, u32, u32, u32))CFG[0])(file, dst, CFG[3 + 3 * i], CFG[4 + 3 * i]);
        else LOAD_SYNC(file, dst, CFG[3 + 3 * i], CFG[4 + 3 * i]);
        { u32 k, sum = 0; const volatile u8 *p = (const volatile u8 *)(dst | 0x20000000);
          for (k = 0; k < CFG[4 + 3 * i]; k++) sum = sum * 31 + p[k];
          RES[7 + 4 * i] = sum; }
        RES[6 + 4 * i] = 0xD0E0 + i;
        RES[1] = i + 1;
    }
    RES[0] = 0x22220000 | n;
}
