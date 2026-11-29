/* Prototype consolidation of wl_intr_task.c rows 0x023999D0..0x0239A284. */

#pragma exceptions off
#pragma dont_inline on

unsigned short *fn_023999D0(unsigned short *, int);
int fn_02399A44(void);
void fn_02399B30(void);
int fn_02399C24(void);
void fn_0239A00C(void);
int fn_0239A230(void);

extern int fn_02394E7C();
extern void fn_02395434(unsigned short *, unsigned short *, int);
extern int fn_023A06F0(void);
extern int fn_023A07BC(int);
extern void fn_02396CF0(void);
extern void fn_0239AE84(int, int);
extern void fn_02394FC4(int);
extern void fn_02394D84(int, int, int);
extern void fn_02394DF8(int, int);
extern void fn_0239477C(int, int);
extern void fn_023A2F48(unsigned short *);
extern void fn_023A3848(unsigned short *);
extern int fn_023A3A3C(unsigned short *);
extern int fn_023A3714(unsigned short *);
extern void fn_0239F108(void);
extern int fn_0239B3A4(void);
extern int *dat_0380FFF4;


/* 0x0239A230 */
int fn_0239A230(void)
{
    unsigned short *q;
    unsigned int result;

    q = (unsigned short *)((int)dat_0380FFF4 + 0x300);
    if (q[0x50] != 0)
        fn_0239F108();
    q = (unsigned short *)((int)dat_0380FFF4 + 0x200);
    result = ((unsigned int)q[0x7F] << 25) >> 31;
    if (result)
        return fn_0239B3A4();
    return result;
}

/* 0x0239A00C */
typedef struct {
    unsigned short status;
    unsigned short clientBits;
    unsigned short retry;
    unsigned short reqRate;
    unsigned short rate;
    unsigned short length;
    unsigned short frameCtrl;
    unsigned short duration;
} WlTxFrame;

typedef struct {
    unsigned short deAuthAction;
    unsigned short station;
    unsigned short time;
    unsigned short bodyLength;
    WlTxFrame frame;
} WlTxHeapFrame;

typedef struct {
    unsigned short active;
    unsigned short pendingCount;
    unsigned short count;
    unsigned short unk_06;
    unsigned char *frame;
    WlTxHeapFrame *heapFrame;
    void (*callback)(void *frame, unsigned int result);
} WlTxDesc;

void fn_0239A00C(void) {
    char *txqbase = *(char **)0x0380FFF4 + 0x3E4;
    int i;
    WlTxDesc *desc;
    unsigned int diff;

    for (i = 2; i >= 0; i--) {
        desc = &((WlTxDesc *)(*(char **)0x0380FFF4 + 0x3E4))[i];
        if (*(volatile unsigned short *)(0x048080A0 + i * 4) & 0x8000)
            continue;
        if (!desc->active)
            continue;
        if (desc->heapFrame) {
            desc->heapFrame->frame.status = ((WlTxFrame *)desc->frame)->status;
            desc->heapFrame->frame.frameCtrl = ((WlTxFrame *)desc->frame)->frameCtrl;
            if (((WlTxFrame *)desc->frame)->frameCtrl & 0x4000) {
                WlTxFrame *frame = (WlTxFrame *)desc->frame;
                if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x61C) & 8) {
                    unsigned short *icv = (unsigned short *)(((unsigned int)&frame->frameCtrl + frame->length - 7) & ~1u);
                    if (icv[0] == 0 && icv[1] == 0) {
                        diff = (unsigned short)(*(unsigned int *)(*(char **)0x0380FFF4 + 0x3A4) - desc->heapFrame->time);
                        *(volatile unsigned short *)0x04808032 = 0;
                        *(volatile unsigned short *)0x04808032 = 0x8000;
                        *(unsigned short *)(*(char **)0x0380FFF4 + 0x3B6) += 1;
                        if (diff > *(unsigned short *)(*(char **)0x0380FFF4 + 0x388)) {
                            desc->heapFrame->frame.status = 2;
                            desc->count++;
                            *(unsigned short *)(txqbase + 0xB0) += 1;
                            desc->callback(desc->heapFrame, 1);
                            continue;
                        }
                        desc->heapFrame->frame.retry = 0;
                        *(volatile unsigned short *)(0x048080A0 + i * 4) |= 0x8000;
                        continue;
                    }
                }
                desc->heapFrame->frame.retry += (unsigned short)(frame->retry & 255);
            } else {
                desc->heapFrame->frame.retry = ((WlTxFrame *)desc->frame)->retry & 255;
            }
            desc->count++;
            desc->callback(desc->heapFrame, 2);
        } else {
            desc->count++;
            desc->callback(desc->frame, 3);
        }
    }
}

/* 0x02399C24 */
struct Sub300_9C24 { unsigned char pad00[0x16]; unsigned short :1, f16b1:1, :0; unsigned char pad18[0x7E]; unsigned short f96; };
struct Sub400_9C24 { unsigned char pad00[0x9A]; unsigned short f9A; unsigned short f9C; };
struct Sub600_9C24 { unsigned char pad00[0x1C]; unsigned short f1C; };
struct Base_9C24 {
    unsigned char pad000[0x300]; struct Sub300_9C24 s3; unsigned char pad396[0x68];
    struct Sub400_9C24 s4; unsigned char pad49E[0x162]; struct Sub600_9C24 s6;
};

int fn_02399C24(void) {
    volatile int arr[11];
    unsigned short *v1;
    unsigned short *v4;
    unsigned short *v8;
    int v10;
    unsigned short v5;
    int *v0;
    int c1, c2;
    int c7;
    int v2;
    int result;
    int v6;
    unsigned short *v7;
    unsigned short v9;
    unsigned int i;

#pragma opt_propagation off
    arr[0] = 0;
    v0 = (int *)0x380FFF4;
    v1 = (unsigned short *)0x480805A;
    arr[3] = 0;
    c1 = 1;
    arr[9] = 0;
    c7 = 7;
    arr[8] = 0;
    arr[6] = 0;
    c2 = 2;
    arr[7] = 6;
    arr[4] = arr[0];
    arr[5] = 9;
    arr[10] = arr[0];
    arr[2] = 8;
    arr[1] = 16;
    while (1) {
        v2 = *v1;
        result = *v0;
        if (v2 == ((struct Base_9C24 *)result)->s4.f9C)
            return result;
        v4 = (unsigned short *)(0x4804000 + 2 * v2);
        if ((unsigned int)(v4 + 1) < 0x4805F60)
            v5 = v4[1];
        else
            v5 = *(unsigned short *)((char *)(v4 + 1) - ((struct Base_9C24 *)result)->s3.f96);
        if (*v4 == 0xFFFF) {
            *v1 = v5;
        } else {
            if ((unsigned int)(v4 + 4) < 0x4805F60)
                v6 = v4[4];
            else
                v6 = *(unsigned short *)((char *)(v4 + 4) - ((struct Base_9C24 *)result)->s3.f96);
            v7 = fn_023999D0(v4, v6);
            v8 = v7;
            *v1 = v5;
            if (v7 == 0) {
                if ((*v4 & 0xF) == 0xC)
                    fn_02394FC4(arr[1]);
                else
                    fn_02394FC4(arr[2]);
            } else {
                if ((((struct Base_9C24 *)*v0)->s6.f1C & 8) != 0 && (v8[10] & 0x4000) != 0)
                    { struct Sub400_9C24 *sub = (struct Sub400_9C24 *)((char *)*v0 + 0x400); sub->f9A = arr[3]; }
                v9 = v8[4];
                v10 = c1;
                if ((v9 & 0x200) != 0) {
                    if (((unsigned)(v8[10] << 21) >> 31) == 1 || ((unsigned)(v8[21] << 28) >> 28) != 0) {
                        v10 = arr[4];
                        fn_02394D84(*v0 + 0x14C, *v0 + 0x1AC, (int)(v8 - 8));
                        fn_0239477C(c2, arr[5]);
                    }
                } else {
                    switch (v9 & 0xF) {
                    case 8:
                        if ((v8[10] & 0xF) == 8) {
                            v10 = arr[6];
                            fn_02394D84(*v0 + 0x14C, *v0 + 0x188, (int)(v8 - 8));
                            fn_0239477C(c2, arr[7]);
                        }
                        break;
                    case 1:
                        if (v8[10] == 0x80)
                            fn_023A2F48(v8);
                        break;
                    case 0:
                        if ((v8[10] & 0xF) == 0) {
                            v10 = arr[8];
                            fn_02394D84(*v0 + 0x14C, *v0 + 0x1A0, (int)(v8 - 8));
                            fn_0239477C(c1, c7);
                        }
                        break;
                    case 5:
                        if ((v8[10] & 0xE7FF) == 0xA4) {
                            v10 = arr[9];
                            fn_02394D84(*v0 + 0x14C, *v0 + 0x1A0, (int)(v8 - 8));
                            fn_0239477C(c1, c7);
                        }
                        break;
                    case 14:
                    case 15:
                        if ((v8[10] & 0xE7BF) == 0x118)
                            fn_023A3848(v8);
                        break;
                    case 12:
                        if ((v8[10] & 0xE7FF) == 0x228) {
                            if ((((struct Base_9C24 *)*v0)->s3.f16b1) == 0)
                                *(unsigned short *)0x480803C = c1;
                            ++*(int *)(*v0 + 0x564);
                            v10 = fn_023A3A3C(v8);
                        }
                        break;
                    case 13:
                        if ((v8[10] & 0xE7FF) == 0x218) {
                            ++*(int *)(*v0 + 0x568);
                            v10 = fn_023A3714(v8);
                        }
                        break;
                    }
                }
                if (v10 != 0)
                    fn_02394DF8(*v0 + 0x14C, (int)(v8 - 8));
                if ((((struct Base_9C24 *)*v0)->s6.f1C & 1) != 0) {
                    i = arr[10];
                    do {
                        if ((unsigned int)v4 >= 0x4805F60)
                            v4 = (unsigned short *)((char *)v4 - ((struct Base_9C24 *)*v0)->s3.f96);
                        *v4++ = 0xFFFF;
                        ++i;
                    } while (i < 7);
                }
            }
        }
        ++arr[0];
    }
}
#pragma opt_propagation reset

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


void fn_02399B30(void) {
    struct Sub3E4_9B30 *v0;
    int *v1;
    unsigned short v2;

    v0 = &((struct Base_9B30 *)*(int *)0x380FFF4)->sE;
    if (*(unsigned short *)(v0->f90 + 0x10) != *(unsigned short *)(v0->f44 + 2))
        fn_02399C24();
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
    fn_0239AE84(*(int *)0x380FFF4 + 0x14C, v0->f90);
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


int fn_02399A44(void) {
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
unsigned short *fn_023999D0(unsigned short *a1, int a2) {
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
