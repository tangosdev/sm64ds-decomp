/* ARM7 SPI power-management translation unit: command processing, register access,
 * utility switching and sleep. fn_02389D40 remains a separate asm-primitive row;
 * mwccarm emits mixed asm before C, so it cannot be grouped at its ROM position.
 * Definitions are in reverse storage order, matching mwccarm's .text emission. */

extern int OS_DisableInterrupts(void);
extern int OS_RestoreInterrupts(int a1);
extern int fn_023883E0(int a1);
extern int fn_023883C8(int a1);
extern int fn_023883FC(int a1, int a2);
extern int fn_02388384(int a1);
extern int PXI_SendWordByFifo(int a1, int a2, int a3);
extern void fn_02388CD8(int a1);
extern int OS_Terminate(void);
extern int OS_DisableIrqMask(int a1);
extern void OS_EnableIrqMask(int a1);
extern void EXIi_SelectRcnt(int a1);
extern void EXIi_SetBitRcnt0L(int a1, int a2);
extern void fn_02383374(void);
extern void OS_SetIrqMask(int a1);
extern void fn_023833CC(void);

/* Power-management/key-interrupt state of the retail vintage (coined names). */
static int PMi_State;
static unsigned short PMi_IntrWork[22];
static unsigned short PMi_EnableMask;
static unsigned short PMi_KeyInput;
#define unk_38094E4 PMi_State
#define unk_38094E8 PMi_IntrWork
#define unk_38094E0 PMi_EnableMask
#define unk_38094DC PMi_KeyInput
extern int pm_initial_led_pattern;

extern int PM_SetLEDPattern(int a1);
extern void fn_02389D40(void);

int fn_02389BA0(void);
int *fn_02389A6C(int a1);
int *fn_02389A04(int a1);
volatile unsigned short *fn_023899E8(int a1);
volatile unsigned short *fn_02389958(int a1, int a2);
int fn_02389898(int a1);
int PMi_SetControl(int a1);
int PMi_ResetControl(int a1);
int PMi_SendPxiData(int a1);
int PMi_SendPxiCommand(int a1, int a2, int a3);
unsigned short *PM_Init(void);
void PMi_SetRegister(int a1);
int PM_ExecuteProcess(int *a1);

int fn_02389BA0(void) {
    int v2;
    int v3;
    int v4;
    unsigned short v0;
    unsigned short v1;
    v1 = *(volatile unsigned short *)0x4000208;
    *(volatile unsigned short *)0x4000208 = 0;
    v2 = OS_DisableInterrupts();
    v3 = OS_DisableIrqMask(0x1FFFFFF);
    v4 = fn_02389898(0);
    PM_SetLEDPattern(2);
    fn_02389A04(2);
    fn_02389A04(2);
    fn_023833CC();
    PMi_ResetControl(1);
    if ((unk_38094E0 & 1) != 0) {
        *(volatile unsigned short *)0x4000132 = unk_38094DC | 0x4000;
        OS_EnableIrqMask(0x1000);
    }
    if ((unk_38094E0 & 4) != 0)
        OS_EnableIrqMask(0x400000);
    if ((unk_38094E0 & 2) != 0) {
        v0 = *(volatile unsigned short *)0x4000134;
        EXIi_SelectRcnt(0x8000);
        EXIi_SetBitRcnt0L(64, 64);
        EXIi_SetBitRcnt0L(256, 256);
        OS_EnableIrqMask(0x80);
    }
    if ((unk_38094E0 & 8) != 0)
        OS_EnableIrqMask(0x100000);
    if ((unk_38094E0 & 0x10) != 0)
        OS_EnableIrqMask(0x2000);
    OS_RestoreInterrupts(v2);
    (void)*(volatile unsigned short *)0x4000208;
    *(volatile unsigned short *)0x4000208 = 1;
    fn_02389D40();
    fn_02389958(0, v4);
    *(volatile unsigned short *)0x4000134 = v0;
    PMi_SetControl(1);
    fn_02383374();
    ((int *)unk_38094E8)[8] = 0;
    PMi_SendPxiCommand(98, 0, 0);
    OS_DisableInterrupts();
    OS_SetIrqMask(v3);
    OS_RestoreInterrupts(v2);
    {
        int result = *(volatile unsigned short *)0x4000208;
        *(volatile unsigned short *)0x4000208 = v1;
        return result;
    }
}

int *fn_02389A6C(int a1) {
    int *result;
    switch ((unsigned int)a1) {
    case 1:
        PM_SetLEDPattern(1);
        result = fn_02389A04(1);
        break;
    case 2:
        PM_SetLEDPattern(3);
        result = fn_02389A04(3);
        break;
    case 3:
        PM_SetLEDPattern(2);
        result = fn_02389A04(2);
        break;
    case 4:
        result = (int *)PMi_SetControl(4);
        break;
    case 5:
        result = (int *)PMi_ResetControl(4);
        break;
    case 6:
        result = (int *)PMi_SetControl(8);
        break;
    case 7:
        result = (int *)PMi_ResetControl(8);
        break;
    case 8:
        result = (int *)PMi_SetControl(12);
        break;
    case 9:
        result = (int *)PMi_ResetControl(12);
        break;
    case 10:
        result = (int *)PMi_SetControl(1);
        break;
    case 11:
        result = (int *)PMi_ResetControl(1);
        break;
    case 12:
        result = (int *)PMi_SetControl(2);
        break;
    case 13:
        result = (int *)PMi_ResetControl(2);
        break;
    case 15:
        result = (int *)PMi_ResetControl(64);
        break;
    case 14:
        fn_023833CC();
        PMi_ResetControl(1);
        result = (int *)PMi_SetControl(64);
        break;
    default:
        result = (int *)a1;
        break;
    }
    return result;
}

int *fn_02389A04(int a1) {
    int save = a1;
    switch (save) {
    case 1:
        PMi_ResetControl(16);
        break;
    case 3:
        PMi_SetControl(48);
        break;
    case 2:
        PMi_ResetControl(32);
        PMi_SetControl(16);
        break;
    default:
        OS_Terminate();
        break;
    }
    {
        int *r = &pm_initial_led_pattern;
        *r = save;
        return r;
    }
}

volatile unsigned short *fn_023899E8(int a1) {
    volatile unsigned short *r0 = (volatile unsigned short *)0x40001C0;
    *r0 = 0x8002 | (a1 << 11);
    return r0;
}

volatile unsigned short *fn_02389958(int a1, int a2) {
    int s1 = a1;
    int s2 = a2;
    volatile unsigned short *dp = (volatile unsigned short *)0x40001C2;
    {
        volatile unsigned short *p = (volatile unsigned short *)0x40001C0;
        int one = 1;
        while ((*p & 0x80) != 0)
            fn_02388CD8(one);
    }
    fn_023899E8(1);
    {
        unsigned char t = s1;
        *dp = t & 0xFF;
    }
    {
        volatile unsigned short *p = (volatile unsigned short *)0x40001C0;
        int one = 1;
        while ((*p & 0x80) != 0)
            fn_02388CD8(one);
    }
    fn_023899E8(0);
    *dp = s2 & 0xFF;
    return dp;
}

int fn_02389898(int a1) {
    int save = a1;
    {
        volatile unsigned short *p = (volatile unsigned short *)0x40001C0;
        int one = 1;
        while ((*p & 0x80) != 0)
            fn_02388CD8(one);
    }
    fn_023899E8(1);
    {
        unsigned char t = save | 0x80;
        *(volatile unsigned short *)0x40001C2 = t & 0xFF;
    }
    {
        volatile unsigned short *p = (volatile unsigned short *)0x40001C0;
        int one = 1;
        while ((*p & 0x80) != 0)
            fn_02388CD8(one);
    }
    fn_023899E8(0);
    *(volatile unsigned short *)0x40001C2 = 0;
    {
        volatile unsigned short *p = (volatile unsigned short *)0x40001C0;
        int one = 1;
        while ((*p & 0x80) != 0)
            fn_02388CD8(one);
    }
    return (unsigned char)(unsigned short)(*(volatile unsigned short *)0x40001C2 & 0xFF);
}

int PMi_SetControl(int a1) {
    int save = a1;
    int idx = fn_02389898(0);
    idx |= save;
    return (int)fn_02389958(0, idx);
}

int PMi_ResetControl(int a1) {
    int save = a1;
    int idx = fn_02389898(0);
    idx &= ~save;
    idx = (unsigned char)idx;
    return (int)fn_02389958(0, idx);
}

int PMi_SendPxiData(int a1) {
    int save = a1;
    int eight = 8;
    int zero = 0;
    int r;
    do {
        r = PXI_SendWordByFifo(eight, save, zero);
    } while (r != 0);
    return r;
}

int PMi_SendPxiCommand(int a1, int a2, int a3) {
    int v1 = a3 & 0xFFFF;
    int v2 = (a1 & 0x3C00000) << 22;
    int v3 = (a2 & 0x3F0000) << 16;
    return PMi_SendPxiData(v1 | (v2 | v3));
}

unsigned short *PM_Init(void) {
    unk_38094E4 = 1;
    ((int *)unk_38094E8)[8] = 0;
    {
        int i = 0;
        do {
            unk_38094E8[i] = 0;
            i++;
        } while (i < 16);
    }
    return unk_38094E8;
}

void PMi_SetRegister(int a1) {
    if ((a1 & 0x2000000) != 0) {
        int i = 0;
        do {
            unk_38094E8[i] = 0;
            i++;
        } while (i < 16);
    }
    unk_38094E8[((unsigned)(a1 & 0xF0000)) >> 16] = (unsigned short)a1;
    if ((a1 & 0x1000000) == 0)
        return;
    {
        int v4 = unk_38094E8[0];
        unsigned int v5 = ((unsigned)(v4 & 0xFF00) << 8) >> 16;
        switch (v5) {
        case 0x60:
            fn_023883FC(0x60, 0);
            break;
        case 0x61:
            if (fn_023882B0(3, v5, 2, (unsigned char)v4, unk_38094E8[1] & 0xFFFF) == 0)
                fn_023883FC(v5, 4);
            break;
        case 0x64:
            if (fn_023882B0(3, v5, 2, (unsigned char)v4, unk_38094E8[1] & 0xFFFF) == 0)
                fn_023883FC(v5, 4);
            break;
        case 0x65:
            if (fn_023882B0(3, v5, 1, v4 & 0xFFFF) == 0)
                fn_023883FC(v5, 4);
            break;
        case 0x63: {
            int b = v4 & 0xFF;
            int h = unk_38094E8[1] & 0xFFFF;
            if (fn_023882B0(3, v5, 1, (b << 16) | h) == 0)
                fn_023883FC(v5, 4);
            break;
        }
        case 0x66:
            PM_SetLEDPattern((unsigned char)v4);
            fn_023883FC(0x66, 0);
            break;
        case 0x67:
            fn_023883FC(0x67, (unsigned short)PM_GetLEDPattern());
            break;
        default:
            fn_023883FC(v5, 1);
            break;
        }
    }
}

int PM_ExecuteProcess(int *a1) {
    int v2 = OS_DisableInterrupts();
    if (fn_023883E0(3) == 0) {
        OS_RestoreInterrupts(v2);
        return fn_023883FC((unsigned short)a1[1], 4);
    }
    fn_023883C8(3);
    OS_RestoreInterrupts(v2);
    {
        int v4 = a1[1];
        switch (v4) {
        case 'a':
            ((int *)unk_38094E8)[8] = 1;
            unk_38094E0 = a1[2];
            unk_38094DC = a1[3];
            fn_02389BA0();
            break;
        case 'd': {
            int v6, v7;
            ((int *)unk_38094E8)[8] = 4;
            v6 = a1[2];
            ((int *)unk_38094E8)[10] = v6;
            v7 = a1[3];
            ((int *)unk_38094E8)[9] = v7;
            fn_02389958((unsigned short)v6, v7 & 0xFF);
            fn_023883FC(0x64, 0);
            break;
        }
        case 'e': {
            int v9, v10, v11;
            ((int *)unk_38094E8)[8] = 3;
            v9 = a1[2];
            ((int *)unk_38094E8)[10] = v9;
            v10 = (unsigned short)v9;
            v11 = fn_02389898(v10);
            fn_023883FC((unsigned short)(v10 + 112), v11);
            break;
        }
        case 'c': {
            int t;
            ((int *)unk_38094E8)[8] = 2;
            t = a1[2];
            ((int *)unk_38094E8)[9] = t;
            fn_02389A6C(t);
            fn_023883FC(0x63, 0);
            break;
        }
        case 'f':
            fn_02389A04(a1[2]);
            break;
        default:
            fn_023883FC((unsigned short)v4, 1);
        }
    }
    return fn_02388384(3);
}

