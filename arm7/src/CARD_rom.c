/* Card ROM reads (ARM7). mwccarm emits the functions in reverse source order. */

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct CARDRomStat {
    void (*read_func)(struct CARDRomStat *);
    u32 ctrl;
    u8 *cache_page;
    u32 dummy[5];
    u8 cache_buf[0x200];
} CARDRomStat;

CARDRomStat rom_stat __attribute__((aligned(32)));

extern int dat_038087A0[];
extern int dat_03806E60[];
extern void CARDi_InitCommon(void);
extern void MI_StopDma(unsigned int);
extern void fn_02382DC0(void *, void *, unsigned int);

int CARDi_ReadFromCache(CARDRomStat *);
void CARDi_SetRomOp(unsigned int, unsigned int);
int CARDi_ReadRomCore(CARDRomStat *);
int CARDi_ReadRomIDCore(void);
int CARDi_ReadRom(unsigned int, int, int, int);
int *CARD_Init(void);

/* 0x02387FA0: cache copy */
int CARDi_ReadFromCache(CARDRomStat *a1)
{
    int *v1 = dat_038087A0;
    unsigned int v2 = (unsigned int)v1[7] & ~0x1FF;
    if (v2 == (unsigned int)a1->cache_page) {
        unsigned int v3 = (unsigned int)v1[7] - v2;
        unsigned int v4 = 0x200 - v3;
        if (v4 > (unsigned int)v1[9])
            v4 = v1[9];
        fn_02382DC0(a1->cache_buf + v3, (void *)v1[8], v4);
        v1[7] += v4;
        v1[8] += v4;
        v1[9] -= v4;
    }
    return v1[9] != 0;
}

/* 0x02387F00: SetRomOp */
void CARDi_SetRomOp(unsigned int a1, unsigned int a2)
{
    while (*(volatile int *)0x40001A4 & 0x80000000)
        ;
    *(volatile unsigned char *)0x40001A1 = 0xC0;
    *(volatile unsigned char *)0x40001A8 = a1 >> 24;
    *(volatile unsigned char *)0x40001A9 = a1 >> 16;
    *(volatile unsigned char *)0x40001AA = a1 >> 8;
    *(volatile unsigned char *)0x40001AB = a1;
    *(volatile unsigned char *)0x40001AC = a2 >> 24;
    *(volatile unsigned char *)0x40001AD = a2 >> 16;
    *(volatile unsigned char *)0x40001AE = a2 >> 8;
    *(volatile unsigned char *)0x40001AF = a2;
}

/* 0x02387E08: ReadCard loop */
int CARDi_ReadRomCore(CARDRomStat *a1)
{
    int *v2 = dat_038087A0;
    int v8;
    int v3 = (int)a1->cache_buf;
    volatile int *v4 = (volatile int *)0x4100010;
    volatile int *v5 = (volatile int *)0x40001A4;
    unsigned int mask = ~0x1FF;
    unsigned int v9;
    int v10;
    unsigned int v6;
    unsigned int v7;
    do {
        while (1) {
            int t;
            int result;
            v6 = v2[7];
            v7 = v6 & mask;
            if (v7 != v6 || ((v8 = v2[8]) & 3) != 0 || (unsigned int)v2[9] < 0x200) {
                v8 = v3;
                a1->cache_page = (u8 *)v7;
            }
            CARDi_SetRomOp((v7 >> 8) | 0xB7000000, v7 << 24);
            v9 = 0;
            *v5 = a1->ctrl;
            do {
                v10 = *v5;
                if ((v10 & 0x800000) != 0) {
                    t = *v4;
                    if (v9 < 0x200)
                        *(int *)(v8 + 4 * v9++) = t;
                }
            } while ((v10 & 0x80000000) != 0);
            if (v8 != v2[8])
                break;
            dat_038087A0[7] += 512;
            dat_038087A0[8] += 512;
            result = dat_038087A0[9] - 512;
            dat_038087A0[9] = result;
            if (result == 0)
                return result;
        }
        v8 = CARDi_ReadFromCache(a1);
    } while (v8 != 0);
    return v8;
}

/* 0x02387DB0: ReadRomIDCore */
int CARDi_ReadRomIDCore(void)
{
    volatile int *v0;
    CARDi_SetRomOp(0xB8000000, 0);
    *(volatile int *)0x40001A4 = (*(int *)0x27FFE60 & ~0x07000000) | 0xA7000000;
    v0 = (volatile int *)0x40001A4;
    while ((*v0 & 0x800000) == 0)
        ;
    return *(int *)0x4100010;
}

/* 0x02387D38: ROM read setup */
int CARDi_ReadRom(unsigned int a1, int a2, int a3, int a4)
{
    CARDRomStat *v4 = &rom_stat;
    dat_038087A0[0xA] = a1;
    dat_038087A0[7] = a2;
    dat_038087A0[8] = a3;
    dat_038087A0[9] = a4;
    dat_038087A0[0xB] = 0;
    dat_038087A0[0xC] = 0;
    if (a1 <= 3)
        MI_StopDma(a1);
    v4->ctrl = (*(int *)0x27FFE60 & ~0x07000000) | 0xA1000000;
    dat_038087A0[0x2E] = dat_03806E60[2];
    return CARDi_ReadRomCore(v4);
}

/* 0x02387CC8: CARD_Init */
int *CARD_Init(void)
{
    int *v0 = dat_038087A0;
    int *result = (int *)v0[0xE];
    if (result == 0) {
        v0[0xE] = 1;
        v0[9] = 0;
        v0[8] = v0[9];
        v0[7] = v0[8];
        v0[0xA] = -1;
        v0[0xB] = 0;
        v0[0xC] = 0;
        CARDi_InitCommon();
        rom_stat.read_func = (void (*)(CARDRomStat *))CARDi_ReadRomCore;
        result = (int *)&rom_stat;
    }
    return result;
}
