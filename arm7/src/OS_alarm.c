/* ASM IN REFERENCE: hand-written assembly in the original SDK and in the
   reference projects alike (pret/Marionea) — correct representation, not a
   decompilation gap. */
/* OS alarms (ARM7). */

/* Genuine names per nitrosdk os_alarm.c. */
static unsigned short OSi_UseAlarm;
static int OSi_AlarmQueue[2];
#define word_3806FE0 OSi_UseAlarm
#define dword_3806FE4 OSi_AlarmQueue

extern unsigned long long OS_GetTick(void);
extern void OSi_SetTimerReserved(int);
extern void *OSi_EnterDmaCallback(int a1, int a2, int a3);
extern int OS_DisableIrqMask(int);
extern int OS_EnableIrqMask(int a1);
extern unsigned long long fn_0238D38C(unsigned, unsigned, unsigned, unsigned);
extern void OS_Terminate(void);
extern int OS_DisableInterrupts(void);
extern int OS_RestoreInterrupts(int);

struct S12 { int a, b, c; long long v; };

int OSi_SetTimer(int a1);
int OS_InitAlarm(void);
unsigned OS_IsAlarmAvailable(void);
int *OS_CreateAlarm(int *a1);
int *OSi_InsertAlarm(int *a1, long long st);
int OS_SetAlarm(int *a1, unsigned long long stamp, int a4, int a5);
int OS_SetPeriodicAlarm(int *a1, int a2, int a3, int a4, int a5, int a6, int a7);
int OS_CancelAlarm(int *a1);
int OSi_AlarmHandler(void);
void fn_0238208C(void);

/* 0x023824BC */
int OSi_SetTimer(int a1) {
    unsigned long long v2;
    long long v3;
    unsigned int v4;

    v2 = OS_GetTick();
    *(unsigned short *)0x4000106 = 0;
    v3 = ((struct S12 *)a1)->v - v2;
    OSi_EnterDmaCallback(1, (int)fn_0238208C, 0);
    v4 = 0;
    if (v3 - v4 < 0)
        v4 = 0xFFFE;
    else if (v3 < 0x10000)
        v4 = (unsigned short)~(unsigned)v3;
    *(unsigned short *)0x4000104 = (unsigned short)v4;
    *(unsigned short *)0x4000106 = 0xC1;
    return OS_EnableIrqMask(16);
}

/* 0x0238246C */
int OS_InitAlarm(void) {
    unsigned r = word_3806FE0;
    if (r == 0) {
        word_3806FE0 = 1;
        OSi_SetTimerReserved(1);
        dword_3806FE4[0] = 0;
        dword_3806FE4[1] = 0;
        return OS_DisableIrqMask(16);
    }
    return r;
}

/* 0x0238245C */
unsigned OS_IsAlarmAvailable(void) {
    return word_3806FE0;
}

/* 0x0238244C */
int *OS_CreateAlarm(int *a1) {
    *a1 = 0;
    a1[2] = 0;
    return a1;
}

/* 0x0238231C */
int *OSi_InsertAlarm(int *a1, long long st) {
    if (*(unsigned long long *)((int *)a1 + 7) != 0) {
        unsigned long long v6 = OS_GetTick();
        st = *(unsigned long long *)((int *)a1 + 9);
        if (st < v6) {
            unsigned long long vv = *(unsigned long long *)((int *)a1 + 7);
            unsigned long long d = v6 - st;
            unsigned long long w = fn_0238D38C((unsigned)d, (unsigned)(d >> 32), (unsigned)vv, (unsigned)(vv >> 32));
            w += 1;
            st += vv * w;
        }
    }
    a1[3] = (unsigned)st;
    a1[4] = (unsigned)(st >> 32);
    {
        int *i;
        int zero = 0;
        for (i = (int *)dword_3806FE4[0]; i != 0; i = (int *)((int *)i)[6]) {
            unsigned long long m = *(unsigned long long *)((int *)i + 3);
            long long dd = (long long)(st - m);
            if (dd - zero < 0) {
                a1[5] = ((int *)i)[5];
                ((int *)i)[5] = (int)a1;
                a1[6] = (int)i;
                {
                    int *r = (int *)a1[5];
                    if (r != 0) {
                        r[6] = (int)a1;
                        return r;
                    } else {
                        dword_3806FE4[0] = (int)a1;
                        return (int *)OSi_SetTimer((int)a1);
                    }
                }
            }
        }
        {
            int v12;
            a1[6] = 0;
            v12 = dword_3806FE4[1];
            dword_3806FE4[1] = (int)a1;
            a1[5] = v12;
            if (v12 != 0) {
                *(int *)(v12 + 24) = (int)a1;
                return (int *)dword_3806FE4;
            } else {
                dword_3806FE4[1] = (int)a1;
                dword_3806FE4[0] = (int)a1;
                return (int *)OSi_SetTimer((int)a1);
            }
        }
    }
}

/* 0x023822A8 */
int OS_SetAlarm(int *a1, unsigned long long stamp, int a4, int a5) {
    int lock;
    if (a1 == 0 || *a1 != 0)
        OS_Terminate();
    lock = OS_DisableInterrupts();
    a1[7] = 0;
    a1[8] = 0;
    *a1 = a4;
    a1[1] = a5;
    OSi_InsertAlarm(a1, OS_GetTick() + stamp);
    return OS_RestoreInterrupts(lock);
}

/* 0x0238222C */
int OS_SetPeriodicAlarm(int *a1, int a2, int a3, int a4, int a5, int a6, int a7) {
    int t5 = a5;
    int v11;
    if (a1 == 0 || (t5 = a5, *a1 != 0))
        OS_Terminate();
    v11 = OS_DisableInterrupts();
    a1[7] = a4;
    a1[8] = t5;
    a1[9] = a2;
    a1[10] = a3;
    *a1 = a6;
    a1[1] = a7;
    OSi_InsertAlarm(a1, 0);
    return OS_RestoreInterrupts(v11);
}

/* 0x0238219C */
int OS_CancelAlarm(int *a1) {
    int v3 = OS_DisableInterrupts();
    if (*a1 == 0)
        return OS_RestoreInterrupts(v3);
    {
        int v5 = a1[6];
        if (v5 == 0)
            dword_3806FE4[1] = a1[5];
        else
            *(int *)(v5 + 20) = a1[5];
        {
            int v6 = a1[5];
            if (v6 != 0) {
                *(int *)(v6 + 24) = v5;
            } else {
                dword_3806FE4[0] = v5;
                if (v5 != 0)
                    OSi_SetTimer(v5);
            }
        }
        a1[0] = 0;
        a1[7] = 0;
        a1[8] = 0;
        return OS_RestoreInterrupts(v3);
    }
}

/* 0x0238209C */
int OSi_AlarmHandler(void) {
    unsigned long long v0;
    *(volatile unsigned short *)0x4000106 = 0;
    OS_DisableIrqMask(16);
    *(int *)0x0380FFF8 |= 0x10;
    v0 = OS_GetTick();
    {
        int *v2 = (int *)dword_3806FE4[0];
        int *v1 = dword_3806FE4;
        if (v2 == 0)
            return (int)v0;
    if (v0 < *(unsigned long long *)(v2 + 3))
        return OSi_SetTimer((int)v2);
    {
        int v3 = v2[6];
        v1[0] = v3;
        if (v3 == 0)
            v1[1] = 0;
        else
            *(int *)(v3 + 20) = 0;
        {
            int v4 = *v2;
            if (*(unsigned long long *)(v2 + 7) == 0)
                *v2 = 0;
            if (v4 != 0)
                ((void (*)(int))v4)(v2[1]);
            if (*(unsigned long long *)(v2 + 7) != 0) {
                *v2 = v4;
                OSi_InsertAlarm(v2, 0);
            }
        }
        {
            int h = dword_3806FE4[0];
            if (h != 0)
                return OSi_SetTimer(h);
            return h;
        }
    }
    }
}

/* 0x0238208C */
asm void fn_0238208C(void) {
    stmfd sp!, {lr}
    bl OSi_AlarmHandler
    ldmfd sp!, {lr}
    bx lr
}
