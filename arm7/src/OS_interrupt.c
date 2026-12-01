/* OS interrupt table and IE mask primitives (ARM7). */

typedef void (*OSIrqFunction)(void);
typedef struct {
    void (*func)(void *);
    unsigned int enable;
    void *arg;
} OSIrqCallbackInfo;

extern unsigned short OSi_IrqThreadQueue;
extern OSIrqCallbackInfo OSi_IrqCallbackInfo[9];
extern OSIrqFunction OS_IRQTable[25];
extern char unk_3806E14[];
extern char unk_3806E18[];
extern char unk_3806E1C[];
extern int dword_27FFC3C;

static inline void OS_InitThreadQueue(unsigned short *queue) {
    *queue = 0;
}

int *OS_InitIrqTable(void);
unsigned int OS_SetIrqFunction(unsigned int a1, int a2);
void *OSi_EnterDmaCallback(int a1, int a2, int a3);
int OS_SetIrqMask(int a1);
int OS_EnableIrqMask(int a1);
int OS_DisableIrqMask(int a1);

/* 0x02380A20 */
int *OS_InitIrqTable(void) {
    OS_InitThreadQueue(&OSi_IrqThreadQueue);
    dword_27FFC3C = 0;
    return &dword_27FFC3C;
}

/* 0x02380978 */
unsigned int OS_SetIrqFunction(unsigned int a1, int a2) {
    int v2 = 0;
    OSIrqCallbackInfo *v6 = 0;
    do {
        if (a1 & 1) {
            v6 = 0;
            if (v2 >= 8 && v2 <= 11) {
                v6 = &OSi_IrqCallbackInfo[v2 - 8];
            } else if (v2 >= 3 && v2 <= 6) {
                v6 = &OSi_IrqCallbackInfo[v2 + 1];
            } else if (v2 == 0) {
                v6 = &OSi_IrqCallbackInfo[8];
            } else {
                OS_IRQTable[v2] = (OSIrqFunction)a2;
            }
            if (v6 != 0) {
                v6->func = (void (*)(void *))a2;
                v6->arg = 0;
                v6->enable = 1;
            }
        }
        a1 >>= 1;
        ++v2;
    } while (v2 < 25);
    return a1;
}

/* 0x0238092C */
void *OSi_EnterDmaCallback(int a1, int a2, int a3) {
    int v3 = 12 * a1;
    *(int *)(unk_3806E14 + v3) = a2;
    *(int *)(unk_3806E1C + v3) = a3;
    OS_EnableIrqMask(1 << (a1 + 3));
    *(int *)(unk_3806E18 + v3) = 1;
    return unk_3806E18;
}

/* 0x023808F8 */
int OS_SetIrqMask(int a1) {
    volatile unsigned short *r1 = (volatile unsigned short *)0x4000208;
    volatile unsigned int *r2 = (volatile unsigned int *)0x4000210;
    unsigned short save = *r1;
    int v;
    *r1 = 0;
    v = *r2;
    *r2 = a1;
    (void)*r1;
    *r1 = save;
    return v;
}

/* 0x023808C0 */
int OS_EnableIrqMask(int a1) {
    volatile unsigned int *r2 = (volatile unsigned int *)0x4000210;
    volatile unsigned short *r1 = (volatile unsigned short *)0x4000208;
    unsigned short save = *r1;
    int v;
    *r1 = 0;
    v = *r2;
    *r2 = v | a1;
    (void)*r1;
    *r1 = save;
    return v;
}

/* 0x02380884 */
int OS_DisableIrqMask(int a1) {
    volatile unsigned int *r2 = (volatile unsigned int *)0x4000210;
    volatile unsigned short *r1 = (volatile unsigned short *)0x4000208;
    unsigned short save = *r1;
    int v;
    *r1 = 0;
    v = *r2;
    *r2 = v & ~a1;
    (void)*r1;
    *r1 = save;
    return v;
}
