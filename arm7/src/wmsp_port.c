/* WMSP port send-queue translation unit (wmsp_port.c).
 *
 * Genuine-C consolidation: the eight send-queue functions in the
 * source order the retail link implies (memory order is its reverse):
 * InitSendQueue, SendMaKeyData, SendMaMP, MakePortPacket, PutSendQueue,
 * FlushSendQueue, ParsePortPacket, GetTmptt.  Queue entries are 0x18 bytes,
 * 64 slots at status+0x2F4; ready queues at +0x8F8, send queues at +0x908,
 * free list at +0x8F4, mutex at +0x918, in-use flag at +0x92C.
 */


#define WMSP_InitSendQueue fn_02393CA8
#define WMSP_SendMaKeyData fn_02393C18
#define WMSP_SendMaMP fn_02393A90
#define WmspMakePortPacket fn_0239355C
#define WMSP_PutSendQueue fn_0239341C
#define WMSP_FlushSendQueue fn_02393128
#define WMSP_ParsePortPacket fn_02392F18
#define WmspGetTmptt fn_02392E58
#define WMSP_GetWork fn_0238E688
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define OS_LockMutex fn_023817E0
#define OS_UnlockMutex fn_0238176C
#define MIi_CpuClear16 fn_02382C80
#define MI_CpuCopy8 fn_02382C98
#define WMSP_WL_MaMp fn_0238FE74
#define WMSP_WL_MaKeyData fn_0238FF10
#define SDK_div_s32 fn_0238D594

typedef char *va_list;
typedef unsigned short u16;
typedef unsigned int u32;

extern void *WMSP_GetWork(void);
extern u16 *WMSP_GetBuffer4Callback2Wm9(void);
extern int WMSP_ReturnResult2Wm9(u16 *cb);
extern void OS_LockMutex(void *mutex);
extern void OS_UnlockMutex(void *mutex);
extern void MIi_CpuClear16(u16 value, void *dst, int size);
extern int MI_CpuCopy8(int src, void *dst, int size);
extern int WMSP_WL_MaMp(void *buf, int a2, int a3, int txop, int pollBitmap, int tmptt, int tsf, int dataLength, int wmHeader, u16 *sendBuf);
extern u16 *WMSP_WL_MaKeyData(void *buf, u16 dataLength, u16 wmHeader, u16 *sendBuf);
extern int SDK_div_s32(int num, int den);

typedef struct {
    unsigned short h[6];
    int d[3];
} Rec;

typedef struct {
    unsigned short head, tail;
} Pair;

typedef struct {
    unsigned short mode;
    char pad0[0x84];
    unsigned short f43;
    char pad1[0x2F4 - 0x88];
    Rec recs[64];
    unsigned short free_head, free_tail;
    Pair in[4], out[4];
    int lock[5];
    int flag;
} Work;

#pragma opt_propagation off
void WMSP_InitSendQueue(void) {
    volatile unsigned short zero;
    unsigned short i;
    unsigned short k;
    char *base = (char *)WMSP_GetWork();
    char *hi = base + 0x1000;
    char *obj = *(char **)(*(int *)(hi + 0x610));

    OS_LockMutex(obj + 0x918);
    zero = 0;
    MIi_CpuClear16(zero, obj + 0x2F4, 0x600);
    i = 0;
    do {
        unsigned short n = (unsigned short)(i + 1);
        *(unsigned short *)(obj + i * 0x18 + 0x2F4) = n;
        i = n;
    } while (i < 0x3F);
    *(unsigned short *)(obj + i * 0x18 + 0x2F4) = 0xFFFF;
    k = 0;
    *(unsigned short *)(obj + 0x8F4) = k;
    *(unsigned short *)(obj + 0x8F6) = i;
    do {
        *(unsigned short *)(obj + k * 4 + 0x908) = 0xFFFF;
        *(unsigned short *)(obj + k * 4 + 0x90A) = 0xFFFF;
        *(unsigned short *)(obj + k * 4 + 0x8F8) = 0xFFFF;
        *(unsigned short *)(obj + k * 4 + 0x8FA) = 0xFFFF;
        k = (unsigned short)(k + 1);
    } while (k < 4);
    OS_UnlockMutex(obj + 0x918);
}
#pragma opt_propagation on

void WMSP_SendMaKeyData(void) {
    unsigned short slot8;
    unsigned short slotA;
    unsigned short slotC;
    unsigned int buf[0x80];
    char *base = (char *)WMSP_GetWork();
    char *hi = base + 0x1000;
    char *obj = *(char **)(*(int *)(hi + 0x610));
    unsigned short *field = *(unsigned short **)(obj + 0x50);
    if (WmspMakePortPacket(1, *(unsigned short *)(obj + 0x18E), &slotC, field, &slot8, &slotA) == 0) {
        if (*(int *)(obj + 0x24) == 1)
            slotC |= 0x8000;
        unsigned short *ret = WMSP_WL_MaKeyData(buf, slotA, slotC, field);
        if (ret[2] == 0)
            *(unsigned short *)(obj + 0x8A) = 1;
    }
}

int WMSP_SendMaMP(int a1) {
    unsigned short *v2;
    unsigned short *v4;
    int z9;
    unsigned short v7;
    int v8;
    int v3;
    int v5;
    int w9;
    int v10;
    int res;
    unsigned short v11;
    unsigned short v12;
    unsigned short v13;
    int v14[128];

    {
        int *p = (int *)((char *)WMSP_GetWork() + 0x1000);
        v2 = *(unsigned short **)(p[0x184]);
    }
    v3 = 0;
    v4 = *(unsigned short **)((char *)v2 + 80);
    v5 = v2[199];
    if (v2[68] == 1) {
        a1 = 0xFFFF;
        v2[68] = v3;
    }
    if (v2[77] == 1) {
        a1 = 0xFFFF;
        v3 = 1;
        v5 = 0;
        v2[77] = v5;
    }
    res = WmspMakePortPacket(a1, v5, &v13, v4, &v11, &v12);
    if (res == 1)
        return res;
    v7 = (unsigned short)(v2[200] + 2);
    v8 = *(unsigned short *)0x48080F8;
    if (v2[31] == 1) {
        z9 = 0;
        w9 = WmspGetTmptt(v12, v7, a1);
        v13 |= 0x8000;
    } else {
        z9 = 0;
        w9 = 0;
    }
    if (v2[73] == 1) {
        if (v3 == 0) {
            v10 = (unsigned short)(v11 & v2[191]);
        } else {
            v10 = v2[191];
            v7 = 0;
            w9 = v7;
            v2[31]++;
            v13 &= ~0x8000;
        }
    } else {
        v10 = (unsigned short)(a1 & v2[191]);
    }
    return WMSP_WL_MaMp(v14, 0, z9, v7, v10, w9, v8, v12, v13, v4);
}

int WmspMakePortPacket(int a1, int a2, unsigned short *a3, unsigned short *a4, unsigned short *a5, unsigned short *a6) {
    int v15;
    int v16;
    int v28;
    int v29;
    int v30;
    int v31;
    int v32;
    int v33;
    unsigned short *v34;
    unsigned v35;
    unsigned short *v36;
    unsigned short *v37;
    unsigned short *v38;
    int v39;
    int v40;
    int v41;
    int v42;
    int one;
    int za;
    int zb;
    int zc;
    int two;
    int zd;
    int ze;
    int zf;
    int zg;
    unsigned short *v10;
    unsigned short *p5 = a5;
    unsigned short *p6 = a6;
    int v11;
    int v13;
    unsigned short *v17;
    int v18;
    int v19;
    int v20;
    int v21;
    int v22;
    int v24;
    unsigned short v25;
    int v26;
    int v27;
    {
        int *p = (int *)((char *)WMSP_GetWork() + 0x1000);
        v10 = *(unsigned short **)(p[0x184]);
    }
    v11 = *v10;
    if (v11 == 9) {
        v32 = 1;
    } else if (v11 == 10) {
        v32 = 0;
    } else {
        return 1;
    }
    v33 = 0;
    *a3 = 0;
    *p5 = v33;
    *p6 = v33;
    v13 = v33;
    v30 = (unsigned short)(v32 == 1 ? v10[67] : 1);
    if (a2 < 0)
        return 1;
    v15 = 0;
    v31 = 1;
    OS_LockMutex((char *)v10 + 0x918);
    if (*(int *)((char *)v10 + 0x92C) == 1) {
        OS_UnlockMutex((char *)v10 + 0x918);
        return 1;
    }
    one = 1;
    *(int *)((char *)v10 + 0x92C) = 1;
    v34 = v10 + 378;
    v35 = v15;
    v41 = ~(v30 & a1);
    za = v35;
    zb = v35;
    zc = v35;
    two = 2;
    zd = v35;
    ze = v35;
    zf = v35;
    zg = v35;
    while (v35 < 4 && a2 > 2) {
        v36 = (unsigned short *)((char *)v10 + 0x908 + v35 * 4);
        v37 = (unsigned short *)((char *)v10 + 0x8F8 + v35 * 4);
        v38 = v36;
        v39 = 0xFFFF;
        v16 = *(unsigned short *)((char *)v10 + 0x908 + v35 * 4);
        while (v16 != 0xFFFF && a2 > 2) {
            v17 = (unsigned short *)((char *)v34 + v16 * 24);
            v18 = v17[1];
            v42 = (unsigned short)(one << v18);
            if ((unsigned short)(v15 & v42) == 0) {
                v15 |= v42;
                v19 = v17[2];
                v40 = (unsigned short)(v19 & v30);
                if (v32 == 0 || (v40 & v41 & ~1) == 0) {
                    v29 = (v18 & 8) ? one : za;
                    v28 = (v32 != 0 && (v19 | 1) != 0xFFFF) ? one : zb;
                    if ((v17[3] & 1) == 1)
                        ++v17[3];
                    v20 = v29 ? two : zc;
                    v21 = v31 ? zd : two;
                    v22 = v28 ? two : ze;
                    {
                        int s1 = v17[3] + v21;
                        if (s1 + v20 + v22 <= a2) {
                        if (v31 == 0) {
                            a3 = a4;
                            *a4++ = zf;
                            v13 = (unsigned short)(v13 + 2);
                            a2 -= 2;
                        }
                        *a3 |= (v17[1] << 8) & 0xF00;
                        *a3 |= ((unsigned)v17[3] >> 1) & 0xFF;
                        MI_CpuCopy8(*(int *)&v17[6], a4, v17[3]);
                        {
                            int v23 = v17[3];
                            a4 = (unsigned short *)((char *)a4 + (v23 & ~1));
                            v13 = (unsigned short)(v13 + v23);
                            a2 -= v23;
                        }
                        if (v29 == 1) {
                            v24 = v17[4];
                            if ((v24 & 1) != 0) {
                                int t194 = (*(volatile unsigned short *)&v10[194]);
                                int y0 = (*(volatile unsigned short *)&v17[1]) & 7;
                                v26 = (int)((char *)v10 + t194 * 16 + y0 * 2);
                                {
                                    unsigned short *pw = (unsigned short *)((char *)v26 + 0x100);
                                    v25 = pw[0x7A];
                                }
                                *(unsigned short *)(v26 + 0x1F4) = *(unsigned short *)(v26 + 0x1F4) + 1;
                                v17[4] = 2 * v25;
                            } else {
                                v25 = 0x7FFF & (v24 >> 1);
                            }
                            *a4++ = v25;
                            v13 = (unsigned short)(v13 + 2);
                            a2 -= 2;
                        }
                        if (v28 == 1) {
                            *a3 |= 0x1000;
                            *a4++ = v40;
                            v13 = (unsigned short)(v13 + 2);
                            a2 -= 2;
                        }
                        if (v31 == 1)
                            v31 = zg;
                        if (v36[1] == v16)
                            v36[1] = v39;
                        *v38 = *v17;
                        *v17 = 0xFFFF;
                        v27 = v37[1];
                        if (v27 == 0xFFFF)
                            *v37 = v16;
                        else
                            *(unsigned short *)((char *)v34 + v27 * 24) = v16;
                        v37[1] = v16;
                        v15 = (unsigned short)(v15 & ~v42);
                        v33 |= v17[2];
                        v16 = v39;
                        if (v10[74] == 1)
                            goto done;
                    }
                    if (v16 != 0xFFFF)
                        v38 = (unsigned short *)((char *)v34 + v16 * 24);
                    else
                        v38 = v36;
                    v39 = v16;
                    }
                }
            }
            if (v16 != 0xFFFF)
                v16 = *(unsigned short *)((char *)v34 + v16 * 24);
            else
                v16 = *v36;
        }
        v35 = (unsigned short)(v35 + 1);
    }
done:
    *p5 = v33;
    *p6 = v13;
    OS_UnlockMutex((char *)v10 + 0x918);
    return 0;
}

int WMSP_PutSendQueue(int a1, int a2, int a3, int a4, unsigned short a5, int a6, int a7) {
    unsigned short *v11;
    unsigned short *v12;
    unsigned short *v13;
    unsigned short *p199;
    unsigned short *v18;
    int v15;
    int v16;
    int v20;
    {
        int *p = (int *)((char *)WMSP_GetWork() + 0x1000);
        v11 = *(unsigned short **)(p[0x184]);
    }
    v12 = v11 + 378;
    v13 = (unsigned short *)((char *)v11 + 0x908 + a1 * 4);
    if (a5 == 0)
        return 6;
    v15 = ((a2 & 8) != 0) ? 2 : 0;
    p199 = v11 + 0x80;
    if (a5 + v15 > p199[0x47])
        return 6;
    OS_LockMutex((char *)v11 + 0x918);
    v16 = *(v11 + 0x47A);
    if (v16 == 0xFFFF) {
        OS_UnlockMutex((char *)v11 + 0x918);
        return 10;
    }
    v18 = (unsigned short *)((char *)v12 + v16 * 24);
    v11[0x400 + 0x7A] = *v18;
    if (v11[0x47B] == v16)
        v11[0x47B] = 0xFFFF;
    v18[1] = a2;
    v18[2] = a3;
    *(unsigned *)&v18[6] = a4;
    v18[3] = a5;
    *(unsigned *)&v18[8] = a6;
    *(unsigned *)&v18[10] = a7;
    *v18 = 0xFFFF;
    v18[4] = 0xFFFF;
    v18[5] = v11[76];
    v20 = v13[1];
    if (v20 == 0xFFFF)
        *v13 = v16;
    else
        *(unsigned short *)((char *)v12 + v20 * 24) = v16;
    v13[1] = v16;
    OS_UnlockMutex((char *)v11 + 0x918);
    return 2;
}

#pragma opt_common_subs off
int WMSP_FlushSendQueue(int a1, int a2) {
    Work *v2;
    Rec *v3;
    int v8;
    Pair *v10;
    int i;
    Rec *v13;
    int v11;
    int v4, v5, v9, m;
    int v20, v21;
    unsigned short v22;
    unsigned short *v15;

    v2 = **(Work ***)((char *)WMSP_GetWork() + 0x1610);
    v3 = v2->recs;
    v20 = 0;
    v4 = v2->mode;
    if (v4 == 9)
        v5 = 1;
    else if (v4 == 10)
        v5 = v20;
    else
        return v20;
    OS_LockMutex(&v2->lock);
    if (v2->flag == 0) {
        OS_UnlockMutex(&v2->lock);
        return 0;
    }
    {
        int v7 = (v5 == 1) ? v2->f43 : 1;
        v8 = 0;
        v22 = (unsigned short)v7;
    }
    v9 = 0xFFFF;
    do {
        v10 = &v2->in[v8];
        v11 = v9;
        v21 = v9;
        for (i = v10->head; i != v9; i = v10->head) {
            v13 = &v3[i];
            if ((v13->h[2] & v22) != 0 &&
                (a1 != 0 || (a2 & v13->h[2]) != 0) &&
                ((v13->h[1] & 8) != 0 || v13->h[5] != 0)) {
                v20 = 1;
                if (v13->h[5] != 0)
                    --v13->h[5];
                if (a1 == 0)
                    v13->h[2] &= a2;
                if (v13->h[0] == v9)
                    v10->tail = v9;
                v10->head = v13->h[0];
                v13->h[0] = v9;
                if (v11 == v9)
                    v21 = i;
                else
                    v3[v11].h[0] = i;
                v11 = i;
            } else {
                v15 = WMSP_GetBuffer4Callback2Wm9();
                v15[0] = 0x81;
                m = v13->h[2];
                if ((m & v22) == 0) {
                    v15[1] = 0;
                    v13->h[2] = 0;
                } else if (a1 != 0 || (a2 & m) != 0) {
                    v15[1] = 0xF;
                } else {
                    v15[1] = 0;
                }
                v15[4] = 0x14;
                v15[5] = v13->h[1];
                v15[6] = v13->h[2];
                v15[7] = v13->h[3];
                ((int *)v15)[4] = v13->d[0];
                ((int *)v15)[5] = v13->d[1];
                ((int *)v15)[6] = v13->d[2];
                v15[14] = v13->h[4];
                WMSP_ReturnResult2Wm9(v15);
                if (v13->h[0] == v9)
                    v10->tail = v9;
                v10->head = v13->h[0];
                v13->h[0] = v9;
                m = v2->free_tail;
                if (m == v9)
                    v2->free_head = i;
                else
                    v3[m].h[0] = i;
                v2->free_tail = i;
            }
        }
        if (v11 != v9) {
            v3[v11].h[0] = v2->out[v8].head;
            if (v2->out[v8].tail == v9)
                v2->out[v8].tail = v11;
            v2->out[v8].head = v21;
        }
        ++v8;
    } while (v8 < 4);
    v2->flag = 0;
    OS_UnlockMutex(&v2->lock);
    return v20;
}
#pragma opt_common_subs on

void WMSP_ParsePortPacket(int a1, int a2, va_list v18, int v2, int varg_r1, ...) {
    va_list varg_r1a;
    int v4;
    int v19;
    int flag;
    unsigned short *v6;
    unsigned int v7;
    int v8;
    unsigned int v12;
    int v5;
    int v9;
    int v10;
    int v11;
    char *v13;
    unsigned short *tbl;
    unsigned short *v14;
    unsigned short v16;
    va_list v20;
    int *v17;

    varg_r1a = (va_list)&a2;
    v4 = **(int **)((char *)WMSP_GetWork() + 0x1610);
    if (v2 != 0 && (unsigned int)v2 <= ((unsigned short *)v4)[0xC8] &&
        a1 != ((unsigned short *)v4)[0xC2] && (v2 & 1) == 0) {
        v19 = 1;
        tbl = (unsigned short *)(v4 + 0x1F4 + a1 * 16);
        while (v2 > 0) {
            v5 = 0xFFFF;
            if (v19 == 1) {
                v19 = 0;
                v6 = (unsigned short *)varg_r1a;
            } else {
                v6 = (unsigned short *)v18;
                v18 += 2;
                v2 -= 2;
            }
            v7 = *v6;
            v8 = 2 * (v7 & 0xFF);
            if (v8 == 0)
                v8 = 0x200;
            int result = (v7 & 0x1000) != 0;
            flag = (v7 & 0x800) != 0;
            v9 = result ? 2 : 0;
            v10 = flag ? 2 : 0;
            v11 = v8 + v10;
            v11 += v9;
            v2 -= v11;
            if (v2 < 0)
                return;
            v12 = ((unsigned)(v7 & 0xF00) << 8) >> 16;
            v20 = v18;
            v13 = (char *)v18 + v8;
            v18 += v11;
            if (flag == 1) {
                v14 = &tbl[v12 & 7];
                v5 = *(unsigned short *)v13;
                v13 += 2;
                v16 = *v14;
                if ((v16 & 1) != 0) {
                    *v14 = 2 * v5;
                } else {
                    v5 = (unsigned short)(2 * v5);
                    if (v16 == v5)
                        continue;
                    *v14 = v5;
                }
            }
            if (result == 1) {
                result = *(unsigned short *)v13 &
                         (1 << ((unsigned short *)(v4 + 0x100))[0x42]);
                if (result == 0)
                    continue;
            }
            if (v8 > 0) {
                unsigned short fld;
                v17 = (int *)WMSP_GetBuffer4Callback2Wm9();
                *(unsigned short *)v17 = 130;
                *(unsigned short *)((char *)v17 + 2) = 0;
                *(unsigned short *)((char *)v17 + 4) = 21;
                *(unsigned short *)((char *)v17 + 6) = v12;
                v17[2] = varg_r1;
                v17[3] = (int)v20;
                *(unsigned short *)((char *)v17 + 0x10) = v8;
                *(unsigned short *)((char *)v17 + 0x12) = a1;
                fld = ((unsigned short *)(v4 + 0x100))[0x42];
                *(unsigned short *)((char *)v17 + 0x20) = fld;
                *(unsigned short *)((char *)v17 + 0x1A) = v5;
                WMSP_ReturnResult2Wm9((unsigned short *)v17);
            }
        }
    }
}

int WmspGetTmptt(int a1, int a2, int a3) {
    int v3 = 0;
    int i = v3;
    int v5;
    unsigned v6;
    int result;
    for (; i < 16; i++) {
        if (a3 & (1 << i))
            v3 = (unsigned short)(v3 + 1);
    }
    {
        int base = 4 * (a1 + 0x22) + 0x60;
        int t = a2 * v3 + 0x388;
        v5 = base + t;
    }
    v6 = *(volatile unsigned short *)0x04000006;
    if (v6 > 0x104)
        result = (unsigned short)SDK_div_s32(127 * (0x209 - (int)v6), 20);
    else
        result = (unsigned short)SDK_div_s32(127 * (0x102 - (int)v6), 20);
    if ((unsigned)(10 * result) < (unsigned)v5)
        return 0;
    return result;
}

