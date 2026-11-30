/* CARD common control-block setup and command-list insertion. */

extern int OS_CreateThread(int *, int, int, int *, int, int);
extern int OS_WakeupThreadDirect(int);
extern int PXI_SetFifoRecvCallback(int, void *);
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int prev);
extern void OS_SetThreadPriority(void *p, int v);
extern int dword_38087A0[];
extern int unk_38087A0[];
extern int unk_38087E0[];
extern int dword_3808D80;
extern void CARDi_TaskThread(void);
extern void CARDi_OnFifoRecv(void);

int CARDi_InitCommon(void);
int CARD_SetThreadPriority(int la);

/* 0x02387264 */
int CARDi_InitCommon(void) {
    int *v0 = dword_38087A0;
    v0[3] = -3;
    {
        int z = 0;
        v0[4] = z;
        v0[6] = z;
        v0[0] = z;
        v0[2] = z;
        *(unsigned short *)((char *)v0 + 0x14) = z;
        *(unsigned short *)((char *)v0 + 0xBC) = z;
        v0[15] = 4;
        OS_CreateThread(unk_38087E0, (int)CARDi_TaskThread, z, &dword_3808D80, 1024, v0[15]);
    }
    OS_WakeupThreadDirect((int)unk_38087E0);
    return PXI_SetFifoRecvCallback(11, CARDi_OnFifoRecv);
}

/* 0x0238721C */
int CARD_SetThreadPriority(int la) {
    volatile int *base = (volatile int *)((int)unk_38087A0 + 0);
    int prev;
    int old;

    prev = OS_DisableInterrupts();
    old = base[15] ^ 0;
    base[15] = la;
    OS_SetThreadPriority((void *)(base + 16), base[15]);
    OS_RestoreInterrupts(prev);
    return old;
}
