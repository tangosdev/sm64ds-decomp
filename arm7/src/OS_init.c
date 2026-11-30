/* storage 0x02381888 runtime 0x037F9720 size 0x38 wram. Nine BL relocs, no pool.
 * r0 chains through every call — each callee gets the previous return in r0,
 * so no mov r0 is ever emitted. */

extern int OS_InitArena(void);
extern int fn_02382EF8(int);
extern int fn_02380CEC(void);
extern int OS_InitIrqTable(void);
extern int OS_InitTick(int);
extern int OS_InitAlarm(int);
extern int OS_InitThread(void);
extern int OS_InitReset(int);
extern int CTRDG_Init(int);

int OS_Init(void) {
    int v0 = OS_InitArena();
    fn_02382EF8(v0);
    fn_02380CEC();
    v0 = OS_InitIrqTable();
    v0 = OS_InitTick(v0);
    OS_InitAlarm(v0);
    v0 = OS_InitThread();
    v0 = OS_InitReset(v0);
    return CTRDG_Init(v0);
}
