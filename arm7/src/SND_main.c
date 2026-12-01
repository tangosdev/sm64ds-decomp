/* SND main thread and interval timer (ARM7). mwccarm emits the functions in reverse source order. */

typedef int BOOL;
typedef unsigned long long OSTick;

extern int OS_SendMessage(int, int, int);                       /* OS_SendMessage */
extern void OS_ReceiveMessage(int *, int *, int);                  /* OS_ReceiveMessage */
extern long long OS_GetTick(void);                          /* OS_GetTick */
extern void OS_SetPeriodicAlarm(int *alarm, unsigned long long start, unsigned long long period,
                        void (*handler)(void *), void *arg); /* OS_SetPeriodicAlarm */
extern void OS_InitMessageQueue(int *, int *, int);                  /* OS_InitMessageQueue */
extern void OS_CreateAlarm(int *);                              /* OS_CreateAlarm */
extern void OS_CreateThread(int *, void (*)(void *), void *, int *, int, int); /* OS_CreateThread */
extern void OS_WakeupThreadDirect(int *);                              /* OS_WakeupThreadDirect */
extern void fn_02387144(void);                               /* SND_CommandInit */

extern void fn_02384B2C(void);                               /* SND_ExChannelInit */
extern void fn_0238647C(void);                               /* SND_SeqInit */
extern void fn_023869CC(void);                               /* SND_AlarmInit */
extern void fn_02383438(void);                               /* SND_Enable */
extern void fn_0238332C(int, int, int, int);                 /* SND_SetOutputSelector */
extern void fn_02383364(int);                                /* SND_SetMasterVolume */
extern void fn_02384960(void);                               /* SND_UpdateExChannel */
extern void fn_02386D08(void);                               /* SND_CommandProc */
extern void fn_023863F0(int);                                /* SND_SeqMain */
extern void fn_02384664(int);                                /* SND_ExChannelMain */
extern void fn_02386758(void);                               /* SND_UpdateSharedWork */
extern unsigned fn_02383828(void);                           /* SND_CalcRandom */

extern int unk_38070C8;                                      /* sMessageQueue */
extern int dat_038070C8, dat_038070DC, dat_038070FC;         /* queue, messages, alarm */
extern int dat_03807128, dat_038075A0;                       /* thread, stack top */
extern void fn_02380D6C(const char *);

void (*OS_PutString)(const char *) = fn_02380D6C;
static const char snd_alarm_send_message_failure[] = "Failed sound alarm OS_SendMessage\n";

static void fn_02383A88(void *);
static void fn_02383B08(void *);
void fn_02383C2C(int priority);

void fn_02383C74(int priority)
{
    fn_02387144();
    fn_02383C2C(priority);
}

void fn_02383C2C(int priority)
{
    OS_CreateThread(&dat_03807128, fn_02383A88, 0, &dat_038075A0, 0x400, priority);
    OS_WakeupThreadDirect(&dat_03807128);
}

void fn_02383BF4(void)
{
    OS_InitMessageQueue(&dat_038070C8, &dat_038070DC, 8);
    OS_CreateAlarm(&dat_038070FC);
}

void fn_02383B9C(void) {
    unsigned long long tick = OS_GetTick();
    OS_SetPeriodicAlarm(&dat_038070FC, tick + 0x10000, 2728, fn_02383B08, 0);
}

int fn_02383B70(void)
{
    int v;
    OS_ReceiveMessage(&dat_038070C8, &v, 1);
    return v;
}

void fn_02383B54(void) {
    (void)OS_SendMessage((int)&unk_38070C8, 2, 0);
}

static void fn_02383B08(void *arg) {
    (void)arg;
    if (OS_SendMessage((int)&unk_38070C8, 1, 0) == 0)
        OS_PutString(snd_alarm_send_message_failure);
}

static void fn_02383A88(void *arg) {
    int flag;
    int status;

    (void)arg;

    fn_02383BF4();
    fn_02384B2C();
    fn_0238647C();
    fn_023869CC();
    fn_02383438();
    fn_0238332C(0, 0, 0, 0);
    fn_02383364(0x7F);
    fn_02383B9C();

    for (;;) {
        flag = 0;
        status = fn_02383B70();
        switch (status) {
        case 1:
            flag = 1;
            break;
        case 2:
            break;
        default:
            break;
        }
        fn_02384960();
        fn_02386D08();
        fn_023863F0(flag);
        fn_02384664(flag);
        fn_02386758();
        (void)fn_02383828();
    }
}
