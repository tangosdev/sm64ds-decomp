/* PAD XY button sampling (ARM7). */

/* xy-button sampling state: init flag and the periodic alarm object
 * (0x2C bytes, the retail OSAlarm vintage; names coined). */
static int PADi_XYButtonInitialized;
static int PADi_XYButtonAlarm[11];
#define dword_3807084 PADi_XYButtonInitialized
#define unk_3807088 PADi_XYButtonAlarm

extern int OS_IsTickAvailable(void);
extern unsigned OS_IsAlarmAvailable(void);
extern int *OS_CreateAlarm(int *);
extern long long OS_GetTick(void);
extern void OS_SetPeriodicAlarm(int *, long long, long long, void *(*)(void), int);
extern int EXIi_SelectRcnt(int);

int PAD_InitXYButton(int a1);
void *PADi_XYButton_Callback(void);

/* 0x0238328C */
int PAD_InitXYButton(int a1) {
    long long tick;
    if (OS_IsTickAvailable() != 0 && OS_IsAlarmAvailable() != 0)
        goto cont;
    return 0;
cont:
    if (dword_3807084 != 0)
        return 0;
    OS_CreateAlarm(unk_3807088);
    tick = OS_GetTick();
    OS_SetPeriodicAlarm(unk_3807088, tick + 0x82E, 0x82E, PADi_XYButton_Callback, 0);
    dword_3807084 = 1;
    return 1;
}

/* 0x0238324C */
void *PADi_XYButton_Callback(void) {
    int v0 = 0;
    unsigned short reg;
    EXIi_SelectRcnt(0x8000);
    reg = *(volatile unsigned short *)0x4000136;
    if ((reg & 0x80) != 0)
        v0 = 0x8000;
    *(volatile unsigned short *)0x27FFFA8 = v0 | ((reg & 0xB) << 10);
    return (void *)0x27FFFA8;
}
