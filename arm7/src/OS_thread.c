/* OS threads (ARM7). */

typedef unsigned short u16;

typedef struct {
    u16 isNeedRescheduling; /* +0x00 */
    u16 max_entry;          /* +0x02 */
    u16 irqDepth;           /* +0x04 */
    u16 padding;            /* +0x06 */
    int current;            /* +0x08 */
    int list;               /* +0x0C */
    void (*switchCallback)(int, int); /* +0x10 */
    int entry[16];          /* +0x14 */
} OSThreadInfo;

typedef union {
    int words[21];
    OSThreadInfo info;
} OSThreadInfoStorage;

/* Thread-system state of the retail OS vintage (names coined from the nitro
 * layout; the cross-TU externs of the thread-info object in CARD_rom/OS_mutex/
 * OS_irqHandler are a documented leftover). */
static void (*OSi_ThreadCallback)(int, int);
static int **OSi_CurrentThreadPtr;
static int OSi_ThreadInitialized;
static OSThreadInfoStorage OSi_ThreadInfo;
static int OSi_ThreadSentinel;
static int OSi_IdleThread[30];
#define dat_03806E54 OSi_ThreadCallback
#define dat_03806E58 OSi_CurrentThreadPtr
#define dword_3806E5C OSi_ThreadInitialized
#define dat_03806E60 OSi_ThreadInfo
#define dat_03806EB4 OSi_ThreadSentinel
#define unk_3806F2C OSi_IdleThread
extern int SDK_SYS_STACKSIZE;
extern int SDK_IRQ_STACKSIZE;

extern int OS_DisableInterrupts(void);
extern int OS_RestoreInterrupts(int);
extern int OS_GetProcessorMode(void);
extern void OS_Terminate(void);
extern void fn_02382CB4(int, int, int);
extern int fn_02381484(int *);
extern int fn_023814B8(int);
extern void fn_02381420(int, int, int);
extern void OSi_UnlockAllMutex(int);
extern void OS_CreateAlarm(void *);
extern void OS_SetAlarm(void *, unsigned, int, void *, int);
extern void sub_37F8000(void);

int OSi_SearchFreeEntry(void);
int *OSi_InsertThreadToList(int *);
int *OSi_RemoveThreadFromList(int *);
void OS_InitThread(void);
int OS_CreateThread(int, int, int, int, int, int);
int OSi_ExitThread(void);
int OS_SleepThread(unsigned short *);
int OS_WakeupThread(unsigned short *);
int OS_WakeupThreadDirect(int *);
int *OS_SelectThread(void);
int OSi_RescheduleThread(void);
int OS_SetThreadPriority(int *, int);
int OS_Sleep(int);
void OSi_SleepAlarmCallback(int);
int OS_SetSwitchThreadCallback(int);
void fn_02380D6C(void);

/* 0x023813EC */
int OSi_SearchFreeEntry(void) {
    int i;
    for (i = 0; i < 16; i++) {
        if (dat_03806E60.info.entry[i] == 0)
            return i;
    }
    return -1;
}

/* 0x02381384 */
int *OSi_InsertThreadToList(int *node) {
    int *cur;
    int *prev;

    cur = (int *)dat_03806E60.words[3];
    prev = 0;
    while (cur != 0 && *(unsigned int *)((char *)cur + 0x54)
            < *(volatile unsigned int *)((char *)node + 0x54)) {
        prev = cur;
        cur = *(int **)((char *)cur + 0x4C);
    }
    if (prev == 0) {
        *(int *)((char *)node + 0x4C) = dat_03806E60.words[3];
        dat_03806E60.words[3] = (int)node;
    } else {
        *(int *)((char *)node + 0x4C) = *(int *)((char *)prev + 0x4C);
        *(int *)((char *)prev + 0x4C) = (int)node;
    }
    return node;
}

/* 0x0238133C */
int *OSi_RemoveThreadFromList(int *node) {
    int *base;
    int *cur;
    int *prev;
    int *next;

    base = dat_03806E60.words;
    cur = (int *)base[3];
    prev = 0;
    while (cur != 0 && cur != node) {
        prev = cur;
        cur = *(int **)((char *)cur + 0x4C);
    }
    if (prev == 0) {
        next = *(int **)((char *)node + 0x4C);
        dat_03806E60.words[3] = (int)next;
        return dat_03806E60.words;
    }
    next = *(int **)((char *)node + 0x4C);
    *(int **)((char *)prev + 0x4C) = next;
    return next;
}

/* 0x02381210 */
void OS_InitThread(void) {
    int i;
    int stackLo;
    int sysSize;
    int irqEnd;

    if (dword_3806E5C != 0)
        return;
    dword_3806E5C = 1;

    for (i = 0; i < 16; i++)
        dat_03806E60.info.entry[i] = 0;

    dat_03806E58 = (int **)&dat_03806E60.words[2];

    unk_3806F2C[0x15] = 0x10;
    unk_3806F2C[0x14] = 0;
    unk_3806F2C[0x12] = 1;
    unk_3806F2C[0x13] = 0;
    unk_3806F2C[0x16] = 0;
    dat_03806E60.words[5] = (int)unk_3806F2C;
    dat_03806E60.words[3] = (int)unk_3806F2C;
    dat_03806E60.words[2] = (int)unk_3806F2C;

    sysSize = (int)&SDK_SYS_STACKSIZE;
    if (sysSize == 0)
        stackLo = (int)sub_37F8000 - sysSize;
    else
        stackLo = (0x0380FF80 - (int)&SDK_IRQ_STACKSIZE) - sysSize;

    irqEnd = 0x0380FF80 - (int)&SDK_IRQ_STACKSIZE;
    unk_3806F2C[0x1B] = irqEnd;
    unk_3806F2C[0x1A] = stackLo;
    unk_3806F2C[0x1C] = 0;
    *(unsigned int *)(irqEnd - 4) = 0xD73BFDF7u;
    *(unsigned int *)unk_3806F2C[0x1A] = 0xFBDD37BBu;
    *(unsigned short *)((char *)unk_3806F2C + 0x74) = 0;

    *(unsigned short *)((char *)&dat_03806E60 + 2) = 0x10;
    *(unsigned short *)((char *)&dat_03806E60 + 0) = 0;
    *(unsigned short *)((char *)&dat_03806E60 + 4) = 0;
    *(int *)0x027FFFA4 = (int)&dat_03806E60;
    OS_SetSwitchThreadCallback(0);
}

/* 0x02381110 */
int OS_CreateThread(int a1, int a2, int a3, int a4, int a5, int a6) {
    int tok;
    int slot;
    int span;
    int zero;

    tok = OS_DisableInterrupts();
    slot = OSi_SearchFreeEntry();
    if (slot < 0)
        return OS_RestoreInterrupts(tok);
    *(int *)(a1 + 84) = a6;
    *(int *)(a1 + 80) = slot;
    *(int *)(a1 + 72) = 0;
    *(int *)(a1 + 88) = 0;
    dat_03806E60.info.entry[slot] = a1;
    OSi_InsertThreadToList((int *)a1);
    *(volatile int *)((char *)a1 + 108) = a4;
    span = a4 - a5;
    *(volatile int *)((char *)a1 + 104) = span;
    zero = 0;
    *(int *)((char *)a1 + 112) = zero;
    *(int *)(*(volatile int *)((char *)a1 + 108) - 4) = 0xD73BFDF7;
    *(int *)*(volatile int *)((char *)a1 + 104) = 0xFBDD37BB;
    *(short *)(a1 + 116) = (short)zero;
    fn_02381420(a1, a2, a4 - 4);
    *(int *)(a1 + 4) = a3;
    *(int *)(a1 + 60) = (int)OSi_ExitThread;
    {
        volatile int arg0;

        arg0 = 0;
        fn_02382CB4(arg0, span + 4, a5 - 8);
    }
    *(int *)(a1 + 92) = 0;
    *(int *)(a1 + 96) = 0;
    *(int *)(a1 + 100) = 0;
    return OS_RestoreInterrupts(tok);
}

/* 0x023810B8 */
int OSi_ExitThread(void) {
    int *obj;

    OS_DisableInterrupts();
    obj = (int *)*dat_03806E58;
    OSi_UnlockAllMutex((int)obj);
    OSi_RemoveThreadFromList(obj);
    dat_03806E60.info.entry[obj[20]] = 0;
    obj[18] = 2;
    OS_WakeupThread((unsigned short *)((char *)obj + 0x74));
    return OSi_RescheduleThread();
}

/* 0x02381050 */
int OS_SleepThread(unsigned short *a1) {
    int v2 = OS_DisableInterrupts();
    int *v3 = *dat_03806E58;

    if (a1 != 0)
        *a1 |= (unsigned short)(1 << v3[0x14]);
    v3[0x12] = 0;
    OSi_RescheduleThread();
    return OS_RestoreInterrupts(v2);
}

/* 0x02380FE0 */
int OS_WakeupThread(unsigned short *a1) {
    int v2 = OS_DisableInterrupts();
    unsigned int v3 = *a1;
    int *i;

    if (v3 != 0) {
        i = (int *)dat_03806E60.words[3];
        while (i != 0) {
            if ((v3 & (1 << i[0x14])) != 0)
                i[0x12] = 1;
            i = (int *)i[0x13];
        }
        *a1 = 0;
        OSi_RescheduleThread();
    }
    return OS_RestoreInterrupts(v2);
}

/* 0x02380FAC */
int OS_WakeupThreadDirect(int *a1) {
    int v2 = OS_DisableInterrupts();

    a1[0x12] = 1;
    OSi_RescheduleThread();
    return OS_RestoreInterrupts(v2);
}

/* 0x02380F80 */
int *OS_SelectThread(void) {
    int *node;

    for (node = (int *)dat_03806E60.words[3]; node != 0 && node[0x12] != 1; node = (int *)node[0x13])
        ;
    return node;
}

/* 0x02380EC0 */
int OSi_RescheduleThread(void) {
    OSThreadInfo *w = &dat_03806E60.info;
    int *v2;
    int v3;
    int r;

    if (w->irqDepth != 0 || OS_GetProcessorMode() == 0x12) {
        w->isNeedRescheduling = 1;
        return 1;
    }
    v2 = *dat_03806E58;
    v3 = (int)OS_SelectThread();
    if (v2 == (int *)v3)
        return v3;
    if (v3 == 0)
        return v3;
    r = fn_02381484(v2);
    if (r != 0)
        return r;
    if (dat_03806E54 != 0)
        dat_03806E54((int)v2, v3);
    if (w->switchCallback != 0)
        w->switchCallback((int)v2, v3);
    dat_03806E60.info.current = v3;
    return fn_023814B8(v3);
}

/* 0x02380E10 */
int OS_SetThreadPriority(int *a1, int a2) {
    int *v4 = (int *)dat_03806E60.words[3];
    int *v5 = 0;
    int v6 = OS_DisableInterrupts();

    while (v4 != 0 && v4 != a1) {
        v5 = v4;
        v4 = (int *)v4[0x13];
    }
    if (v4 != 0 && v4 != &dat_03806EB4)
        goto work;
    OS_RestoreInterrupts(v6);
    return 0;
work:
    if (v4[0x15] != a2) {
        if (v5 == 0)
            dat_03806E60.words[3] = a1[0x13];
        else
            v5[0x13] = a1[0x13];
        a1[0x15] = a2;
        OSi_InsertThreadToList((int *)a1);
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(v6);
    return 1;
}

/* 0x02380DB0 */
int OS_Sleep(int a1) {
    char v3[44];

    OS_CreateAlarm(v3);
    OS_SetAlarm(v3, ((unsigned)(a1 * 0x82EA)) >> 6, 0,
                (void *)OSi_SleepAlarmCallback, (int)*dat_03806E58);
    return OS_SleepThread(0);
}

/* 0x02380DA4 */
void OSi_SleepAlarmCallback(int a1) {
    OS_WakeupThreadDirect((int *)a1);
}

/* 0x02380D70 */
int OS_SetSwitchThreadCallback(int a1) {
    int v2 = OS_DisableInterrupts();
    int v3 = dat_03806E60.words[4];

    dat_03806E60.words[4] = a1;
    OS_RestoreInterrupts(v2);
    return v3;
}

/* 0x02380D6C */
void fn_02380D6C(void) {
}
