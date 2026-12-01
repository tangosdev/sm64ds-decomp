/* OS vcount alarms (ARM7). */

/* Genuine names per nitrosdk os_valarm.c. */
static unsigned short OSi_UseVAlarm;
static int OSi_VFrameCount;
static int OSi_PreviousVCount;
#define unk_3806FEC OSi_UseVAlarm
#define unk_3806FF0 ((int *)&OSi_VFrameCount)

extern int OS_DisableIrqMask(int a1);
extern int OS_EnableIrqMask(int a1);
extern int OS_SetIrqFunction(int a1, int a2);
extern int OS_DisableInterrupts(void);
extern int OS_RestoreInterrupts(int a1);
extern void OS_Terminate(void);

int OSi_CompareVCount(int a1);
int OSi_SetNextVAlarm(int *a1);
int OS_InitVAlarm(void);
unsigned OS_IsVAlarmAvailable(void);
int *OS_CreateVAlarm(int *a1);
void OSi_InsertVAlarm(int *a1);
int OSi_AppendVAlarm(int *a1);
int OS_SetVAlarm(int *a1, int a2, int a3, int a4);
int OS_SetPeriodicVAlarm(int *a1, int a2, int a3, int a4, int a5);
int OS_CancelVAlarm(int *a1);
int OSi_VAlarmHandler(void);
int *OS_SetVAlarmTag(int *a1, int a2);
int OS_CancelVAlarms(int result);
void fn_02382558(void);

/* 0x02382558 */
asm void fn_02382558(void) {
    stmfd sp!, {lr}
    bl OSi_VAlarmHandler
    ldmfd sp!, {lr}
    bx lr
}

/* 0x02382A80 */
int OSi_CompareVCount(int a1) {
    while (a1 < 0)
        a1 += 0x107;
    while (a1 >= 0x107)
        a1 -= 0x107;
    return a1;
}

/* 0x02382A0C */
int OSi_SetNextVAlarm(int *a1) {
    short *h = (short *)a1;
    int io = *(volatile short *)0x4000006;
    int s;
    OSi_CompareVCount(h[6] - io);
    OS_SetIrqFunction(4, (int)fn_02382558);
    s = h[6];
    *(volatile unsigned short *)0x4000004 = (unsigned short)(
        (*(volatile unsigned short *)0x4000004 & 0x3F)
        | (unsigned)((s & 0xFF) << 8)
        | (unsigned)((s & 0x100) >> 1));
    {
        unsigned d2 = *(volatile unsigned short *)0x4000004;
        *(volatile unsigned short *)0x4000004 = (unsigned short)(d2 | 0x20);
    }
    return OS_EnableIrqMask(4);
}

/* 0x023829C0 */
int OS_InitVAlarm(void) {
    if (unk_3806FEC == 0) {
        unk_3806FEC = 1;
        unk_3806FF0[0] = 0;
        unk_3806FF0[1] = 0;
        return OS_DisableIrqMask(4);
    }
    return (int)&unk_3806FEC;
}

/* 0x023829B0 */
unsigned OS_IsVAlarmAvailable(void) {
    return unk_3806FEC;
}

/* 0x0238299C */
int *OS_CreateVAlarm(int *a1) {
    a1[0] = 0;
    a1[2] = 0;
    a1[7] = 0;
    return a1;
}

/* 0x023828BC */
void OSi_InsertVAlarm(int *a1) {
    unsigned v2 = *(volatile unsigned short *)0x4000006;
    int *i;
    int v4;
    for (i = (int *)unk_3806FF0[0]; i != 0; ) {
        v4 = OSi_CompareVCount(((short *)a1)[6] - (int)v2);
        {
            int less = v4 < OSi_CompareVCount(((short *)i)[6] - (int)v2);
            if (less == 0)
                goto adv;
        }
        a1[4] = i[4];
        i[4] = (int)a1;
        a1[5] = (int)i;
        {
            int *nx = (int *)a1[4];
            if (nx != 0) {
                nx[5] = (int)a1;
                goto end;
            }
        }
        unk_3806FF0[0] = (int)a1;
        OSi_SetNextVAlarm(a1);
        goto end;
    adv:
        i = (int *)i[5];
    }
    {
        int *v6;
        a1[5] = 0;
        v6 = (int *)unk_3806FF0[1];
        unk_3806FF0[1] = (int)a1;
        a1[4] = (int)v6;
        if (v6 != 0) {
            v6[5] = (int)a1;
            goto end;
        } else {
            unk_3806FF0[1] = (int)a1;
            unk_3806FF0[0] = (int)a1;
            OSi_SetNextVAlarm(a1);
        }
    }
end: ;
}

/* 0x02382874 */
int OSi_AppendVAlarm(int *a1) {
    int *v2;
    a1[5] = 0;
    v2 = (int *)unk_3806FF0[1];
    unk_3806FF0[1] = (int)a1;
    a1[4] = (int)v2;
    if (v2 != 0) {
        v2[5] = (int)a1;
    } else {
        unk_3806FF0[1] = (int)a1;
        unk_3806FF0[0] = (int)a1;
        return OSi_SetNextVAlarm(a1);
    }
    return (int)a1;
}

/* 0x02382810 */
int OS_SetVAlarm(int *a1, int a2, int a3, int a4) {
    int v;
    if (a1 == 0 || *a1 != 0)
        OS_Terminate();
    v = OS_DisableInterrupts();
    a1[6] = 0;
    ((short *)a1)[6] = (short)a2;
    ((short *)a1)[7] = 10;
    a1[0] = a3;
    a1[1] = a4;
    OSi_InsertVAlarm(a1);
    return OS_RestoreInterrupts(v);
}

/* 0x023827AC */
int OS_SetPeriodicVAlarm(int *a1, int a2, int a3, int a4, int a5) {
    int v;
    if (a1 == 0 || *a1 != 0)
        OS_Terminate();
    v = OS_DisableInterrupts();
    a1[6] = 1;
    ((short *)a1)[6] = (short)a2;
    ((short *)a1)[7] = (short)a3;
    a1[0] = a4;
    a1[1] = a5;
    OSi_InsertVAlarm(a1);
    return OS_RestoreInterrupts(v);
}

/* 0x02382724 */
int OS_CancelVAlarm(int *a1) {
    int v3 = OS_DisableInterrupts();
    if (a1[0] == 0)
        return OS_RestoreInterrupts(v3);
    {
        int *v5 = (int *)a1[5];
        if (v5 == 0)
            unk_3806FF0[1] = a1[4];
        else
            v5[4] = a1[4];
        {
            int *v6 = (int *)a1[4];
            if (v6 != 0)
                v6[5] = (int)v5;
            else {
                unk_3806FF0[0] = (int)v5;
                if (v5 != 0)
                    OSi_SetNextVAlarm(v5);
            }
        }
    }
    a1[0] = 0;
    return OS_RestoreInterrupts(v3);
}

/* 0x023825E4 */
int OSi_VAlarmHandler(void) {
    volatile unsigned short *v0;
    int result;
    int *v2;
    int *v3;
    int v4;
    int v5;
    int *v6;
    int v7;
    int *v8;
    OS_DisableIrqMask(4);
    *(volatile unsigned short *)0x4000004 &= ~0x20u;
    *(volatile int *)0x380FFF8 |= 4;
    v0 = (volatile unsigned short *)0x4000006;
    result = *v0;
    v2 = unk_3806FF0;
    v3 = (int *)*v2;
    if (v3 != 0) {
        while (1) {
            v4 = v3[5];
            *v2 = v4;
            if (v4 == 0)
                v2[1] = 0;
            else
                ((int *)v4)[4] = 0;
            v5 = v3[0];
            v3[0] = 0;
            if (v5 != 0)
                ((void (*)(int))v5)(v3[1]);
            v3[7] = 1;
            if (v3[6] != 0) {
                v3[0] = v5;
                OSi_AppendVAlarm(v3);
            }
            v6 = (int *)*v2;
            if (v6 == 0)
                break;
            if (v6[7] != 0)
                break;
            v7 = OSi_CompareVCount((int)*v0 - (int)((short *)v6)[6]);
            v6 = (int *)*v2;
            if (v7 < (int)((short *)v6)[7]
                && OSi_CompareVCount((int)((short *)v6)[6] - (int)((short *)v3)[6])
                    <= (int)((short *)v6)[7]) {
                v3 = v6;
                continue;
            }
            break;
        }
        if (v6 != 0)
            OSi_SetNextVAlarm(v6);
        v8 = (int *)unk_3806FF0[0];
        result = 0;
        while (v8 != 0) {
            v8[7] = 0;
            v8 = (int *)v8[5];
        }
    }
    return result;
}

/* 0x023825DC */
int *OS_SetVAlarmTag(int *a1, int a2) {
    a1[2] = a2;
    return a1;
}

/* 0x02382568 */
int OS_CancelVAlarms(int result) {
    int v1 = result;
    if (result != 0) {
        int v2 = OS_DisableInterrupts();
        int *v3;
        int *v4;
        int z = 0;
        for (v3 = *(int **)unk_3806FF0, v4 = v3 != 0 ? (int *)v3[5] : 0;
             v3 != 0;
             v3 = v4, v4 = v4 != 0 ? (int *)v4[5] : (int *)z) {
            if (v3[2] == v1)
                OS_CancelVAlarm(v3);
        }
        return OS_RestoreInterrupts(v2);
    }
    return result;
}
