/* ARM7 DMA wait and stop control. */

extern int fn_02382AC4(void);
extern int fn_02382AD4(int a1);

void fn_02382C58(unsigned int dmaNo);
int fn_02382C08(int a1);

void fn_02382C58(unsigned int dmaNo) {
    while (*(volatile unsigned int *)(0x040000B0 + ((dmaNo * 3 + 2) << 2)) & 0x80000000) {
    }
}

int fn_02382C08(int a1) {
    int v = fn_02382AC4();
    volatile unsigned short *r = (volatile unsigned short *)(0x40000B0 + 2 * (6 * a1 + 5));
    *r &= ~0x3200u;
    *r &= ~0x8000u;
    (void)*r;
    (void)*r;
    return fn_02382AD4(v);
}
