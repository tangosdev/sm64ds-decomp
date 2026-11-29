/* RX-frame extraction, parent-TBTT task, and MP-end task.
 * Implementation split only: the original WlIntrTask.c evidence covers one six-function TU. */
#pragma exceptions off
#pragma dont_inline on

void WlIntrMpEndTask(void);
int SetParentTbttTxqTask(void);
unsigned short *TakeoutRxFrame(unsigned short *, int);
extern void WlIntrRxEndTask(void);
extern int fn_023A06F0(void);
extern int fn_023A07BC(int);
extern void fn_02396CF0(void);
extern void SendMessageToWmDirect(int, int);
extern int fn_02394E7C();
extern void fn_02395434(unsigned short *, unsigned short *, int);


/* 0x02399B30 */
struct Sub300_9B30 {
    unsigned char pad00[0xA2];
    unsigned short fA2;
};

struct Sub3E4_9B30 {
    unsigned char pad00[0x3C];
    unsigned short f3C;
    unsigned char pad3E[2];
    unsigned short f40;
    unsigned char pad42[2];
    int f44;
    unsigned char pad48[0x48];
    int f90;
    unsigned char pad94[0xC];
    unsigned short fA0;
};

struct Base_9B30 {
    unsigned char pad00[0x300];
    struct Sub300_9B30 s3;
    unsigned char pad3A4[0x40];
    struct Sub3E4_9B30 sE;
};


void WlIntrMpEndTask(void) {
    struct Sub3E4_9B30 *v0;
    int *v1;
    unsigned short v2;

    v0 = &((struct Base_9B30 *)*(int *)0x380FFF4)->sE;
    if (*(unsigned short *)(v0->f90 + 0x10) != *(unsigned short *)(v0->f44 + 2))
        WlIntrRxEndTask();
    v2 = *(unsigned short *)(v0->f44 + 4) & 0xFF;
    if (v2 != 0)
        *(int *)(*(int *)0x380FFF4 + 0x558) += v2;
    else
        ++*(int *)(*(int *)0x380FFF4 + 0x558);
    ++v0->f40;
    *(unsigned short *)(v0->f90 + 0x12) =
        *(unsigned short *)(v0->f90 + 0x10) ^ *(unsigned short *)(v0->f44 + 2);
    v0->fA0 = *(unsigned short *)(v0->f90 + 0x10);
    v0->f3C = 0;
    v1 = (int *)0x380FFF4;
    if (((struct Base_9B30 *)*v1)->s3.fA2 != 0)
        fn_02396CF0();
    SendMessageToWmDirect(*(int *)0x380FFF4 + 0x14C, v0->f90);
}

/* 0x02399A44 */
struct Sub100_9A44 {
    unsigned char pad00[0x60];
    unsigned short f60;
    unsigned char pad62[0xA];
    unsigned short f6C;
    unsigned char pad6E[0xA];
    unsigned short f78;
};

struct Sub400_9A44 {
    unsigned char pad00[0xEA];
    unsigned short fEA, fEC, fEE;
};

struct Base_9A44 {
    unsigned char pad00[0x100];
    struct Sub100_9A44 s1;
    unsigned char pad180[0x286];
    struct Sub400_9A44 s4;
};


int SetParentTbttTxqTask(void) {
    int result;
    int *v1;

    if (*(unsigned short *)0x4808088 == 0 && ((struct Base_9A44 *)*(int *)0x380FFF4)->s1.f78 != 0) {
        *(unsigned short *)0x48080AE = 8;
        return fn_023A06F0();
    }
    v1 = (int *)0x380FFF4;
    if ((((struct Base_9A44 *)*v1)->s4.fEA & ~((struct Base_9A44 *)*v1)->s4.fEE) == 0) {
        *(unsigned short *)0x48080AE = 8;
        if (((struct Base_9A44 *)*v1)->s1.f78 != 0)
            fn_023A06F0();
    }
    *(unsigned short *)0x48080AE = 5;
    if (((struct Base_9A44 *)*(int *)0x380FFF4)->s1.f6C != 0)
        fn_023A07BC(1);
    result = ((struct Base_9A44 *)*(int *)0x380FFF4)->s1.f60;
    if (result != 0)
        return fn_023A07BC(0);
    return result;
}

/* 0x023999D0 */
unsigned short *TakeoutRxFrame(unsigned short *a1, int a2) {
    int v4;
    unsigned short *v6;
    v4 = fn_02394E7C((unsigned short *)(*(int *)0x380FFF4 + 0x14C), a2 + 0x22);
    if (v4 == 0)
        return 0;
    v6 = (unsigned short *)(v4 + 0x10);
    fn_02395434(v6 + 4, a1, a2 + 0xC);
    v6[3] = a2 - 0x18;
    v6[7] = ((unsigned char)v6[7] | (unsigned int)((unsigned char)v6[9] << 16) >> 8);
    return v6;
}


#pragma dont_inline reset
