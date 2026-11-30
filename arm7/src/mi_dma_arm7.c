/* ARM7 DMA wait and stop control. */

extern int OS_DisableInterrupts(void);
extern int OS_RestoreInterrupts(int a1);

void MIi_WaitDma(unsigned int dmaNo);
int MI_StopDma(int a1);

void MIi_WaitDma(unsigned int dmaNo) {
    while (*(volatile unsigned int *)(0x040000B0 + ((dmaNo * 3 + 2) << 2)) & 0x80000000) {
    }
}

int MI_StopDma(int a1) {
    int v = OS_DisableInterrupts();
    volatile unsigned short *r = (volatile unsigned short *)(0x40000B0 + 2 * (6 * a1 + 5));
    *r &= ~0x3200u;
    *r &= ~0x8000u;
    (void)*r;
    (void)*r;
    return OS_RestoreInterrupts(v);
}
