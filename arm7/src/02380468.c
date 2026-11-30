/* storage 0x02380468 runtime 0x037F8300 size 0x114 + 24 pool wram ARM.
 * Six pools (one address twice), sixteen BL calls (three in-pack, two AM9's).
 * The doubled LDRH pair and the dead LDRH are volatile re-reads. */

extern int OS_Init(void);
extern int OS_InitThread(int a1);
extern int fn_023802D4(void);
extern int fn_02382EF8(int a1);
extern int fn_023803C8(void);
extern int fn_02383C74(int a1);
extern int PAD_InitXYButton(int a1);
extern int OS_SetIrqFunction(int a1, int a2);
extern int OS_EnableIrqMask(int a1);
extern int OS_EnableInterrupts(void);
extern int fn_02387184(int a1);
extern int fn_023871B8(int a1);
extern int RTC_Init(int a1);
extern int fn_0238E694(int *a1, int *a2);
extern int SPI_Init(int a1);
extern int fn_02380594(void);
extern int OS_IsResetOccurred(void);
extern int OS_ResetSystem(void);
extern int CTRDG_CheckPullOut_Polling(int a1);
extern int off_37F8420[];
extern int off_37F8424[];
extern int unk_3805F20[];
extern void sub_37F8000(void);

void fn_02380468(void) {
    int v5[13];
    int v6[3];
    int v0, v1, v2, v3, v4;
    v0 = OS_Init();
    OS_InitThread(v0);
    v1 = fn_023802D4();
    fn_02382EF8(v1);
    v2 = fn_023803C8();
    v3 = fn_02383C74(7);
    PAD_InitXYButton(v3);
    OS_SetIrqFunction(1, (int)&sub_37F8000);
    OS_EnableIrqMask(1);
    (void)*(volatile unsigned short *)0x4000004;
    *(volatile unsigned short *)0x4000004 |= 8;
    (void)*(volatile unsigned short *)0x4000208;
    *(volatile unsigned short *)0x4000208 = 1;
    OS_EnableInterrupts();
    fn_02387184(-1);
    fn_023871B8(15);
    RTC_Init(12);
    v5[0] = (int)off_37F8420;
    v5[1] = (int)off_37F8424;
    v5[2] = 1536;
    v5[3] = 5;
    v5[8] = 0;
    v5[9] = 8;
    v5[10] = v2;
    v5[11] = (int)unk_3805F20;
    v5[12] = 448;
    v6[0] = 3;
    v5[7] = 64;
    v6[1] = 4;
    v6[2] = 9;
    fn_0238E694(v5, v6);
    SPI_Init(2);
    for (;;) {
        fn_02380594();
        v4 = OS_IsResetOccurred();
        if (v4 != 0)
            v4 = OS_ResetSystem();
        CTRDG_CheckPullOut_Polling(v4);
    }
}
