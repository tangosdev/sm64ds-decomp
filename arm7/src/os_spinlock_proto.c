/* OS_spinLock.c prototype for the ARM7 wram span 0x02380A40..0x02380D6C.
 * Untracked experiment: genuine pret/pokediamond membership and source order,
 * with address-bearing externs standing in for data/aliases the one-object
 * ARM7 harness does not yet enroll by their SDK names.
 */

typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef int BOOL;

#define TRUE 1
#define FALSE 0

#define HW_INIT_LOCK_BUF      0x027FFFF0
#define HW_CTRDG_LOCK_BUF     0x027FFFE8
#define HW_LOCK_ID_FLAG_SUB   0x027FFFB8

typedef volatile struct OSLockWord {
    u32 lockFlag;
    u16 ownerID;
    u16 extension;
} OSLockWord;

/* Harness aliases: the enrolled ARM7 tree still uses storage names for these. */
extern u32 dat_03806E50;
extern void fn_02382B28(u32 cycle);              /* OS_SpinWait */
extern s32 fn_02382AC4(void);                    /* OS_DisableInterrupts */
extern s32 fn_02382AD8(s32 state);               /* OS_RestoreInterrupts */
extern s32 fn_02382AF0(void);                    /* OS_DisableInterrupts_IrqAndFiq */
extern s32 fn_02382B04(s32 state);               /* OS_RestoreInterrupts_IrqAndFiq */
extern u32 fn_02382EF0(u32 data, u32 *dst);      /* MI_SwapWord */

#define OS_SpinWait fn_02382B28
#define OS_DisableInterrupts fn_02382AC4
#define OS_RestoreInterrupts fn_02382AD8
#define OS_DisableInterrupts_IrqAndFiq fn_02382AF0
#define OS_RestoreInterrupts_IrqAndFiq fn_02382B04
#define MI_SwapWord fn_02382EF0
#define isInitialized dat_03806E50

void OS_InitLock(void);
s32 OSi_DoLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), BOOL disableFiq);
s32 OSi_DoUnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), BOOL disableFiq);
s32 OSi_DoTryLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), BOOL disableFiq);
s32 OS_LockCartridge(u16 lockID);
s32 OS_UnlockCartridge(u16 lockID);
s32 OS_TryLockCartridge(u16 lockID);
void OSi_AllocateCartridgeBus(void);
void OSi_FreeCartridgeBus(void);
u16 OS_ReadOwnerOfLockWord(OSLockWord *lockp);
void OSi_WaitByLoop(void);
s32 OS_UnLockCartridge(u16 lockID);
s32 OS_GetLockID(void);
void OS_ReleaseLockID(u16 lockID);

void OS_InitLock(void)
{
    OSLockWord *lockp;

    if (isInitialized) {
        return;
    }
    isInitialized = TRUE;

    lockp = (OSLockWord *)HW_INIT_LOCK_BUF;
    lockp->extension = 0;
    while (lockp->ownerID != 0x7f) {
        OSi_WaitByLoop();
    }

    ((u32 *)HW_LOCK_ID_FLAG_SUB)[0] = 0xffffffff;
    ((u32 *)HW_LOCK_ID_FLAG_SUB)[1] = 0xffff0000;

    lockp->extension = 0xbf;
}

s32 OSi_DoLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), BOOL disableFiq)
{
    s32 lastLockFlag;

    while ((lastLockFlag = OSi_DoTryLockByWord(lockID, lockp, ctrlFuncp, disableFiq)) > 0) {
        OSi_WaitByLoop();
    }

    return lastLockFlag;
}

s32 OSi_DoUnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), BOOL disableFiq)
{
    s32 lastIntrMode;

    if (lockID != lockp->ownerID) {
        return -2;
    }

    lastIntrMode = disableFiq ? OS_DisableInterrupts_IrqAndFiq() : OS_DisableInterrupts();

    lockp->ownerID = 0;
    if (ctrlFuncp) {
        ctrlFuncp();
    }
    lockp->lockFlag = 0;

    if (disableFiq) {
        OS_RestoreInterrupts_IrqAndFiq(lastIntrMode);
    } else {
        OS_RestoreInterrupts(lastIntrMode);
    }

    return 0;
}

s32 OSi_DoTryLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), BOOL disableFiq)
{
    s32 lastIntrMode = disableFiq ? OS_DisableInterrupts_IrqAndFiq() : OS_DisableInterrupts();
    s32 lastLockFlag = (s32)MI_SwapWord(lockID, (u32 *)&lockp->lockFlag);

    if (!lastLockFlag) {
        if (ctrlFuncp) {
            ctrlFuncp();
        }
        lockp->ownerID = lockID;
    }

    if (disableFiq) {
        OS_RestoreInterrupts_IrqAndFiq(lastIntrMode);
    } else {
        OS_RestoreInterrupts(lastIntrMode);
    }

    return lastLockFlag;
}

s32 OS_LockCartridge(u16 lockID)
{
    return OSi_DoLockByWord(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, OSi_AllocateCartridgeBus, TRUE);
}

s32 OS_UnlockCartridge(u16 lockID)
{
    return OSi_DoUnlockByWord(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, OSi_FreeCartridgeBus, TRUE);
}

s32 OS_TryLockCartridge(u16 lockID)
{
    return OSi_DoTryLockByWord(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, OSi_AllocateCartridgeBus, TRUE);
}

void OSi_AllocateCartridgeBus(void)
{
}

void OSi_FreeCartridgeBus(void)
{
}

u16 OS_ReadOwnerOfLockWord(OSLockWord *lockp)
{
    return lockp->ownerID;
}

void OSi_WaitByLoop(void)
{
    OS_SpinWait(0x1000);
}

asm s32 OS_UnLockCartridge(u16 lockID)
{
    ldr r1, =OS_UnlockCartridge
    bx r1
}

asm s32 OS_GetLockID(void)
{
    ldr r3, =HW_LOCK_ID_FLAG_SUB
    ldr r1, [r3]
    mov r2, #0
    mov r0, #0x80000000
loop1:
    tst r1, r0
    bne found1
    add r2, r2, #1
    cmp r2, #32
    beq found1
    mov r0, r0, lsr #1
    b loop1
found1:
    cmp r2, #32
    movne r0, #0x80
    bne join
    add r3, r3, #4
    ldr r1, [r3]
    mov r2, #0
    mov r0, #0x80000000
loop2:
    tst r1, r0
    bne found2
    add r2, r2, #1
    cmp r2, #32
    beq found2
    mov r0, r0, lsr #1
    b loop2
found2:
    cmp r2, #32
    ldr r0, =0xFFFFFFFD
    bxeq lr
    mov r0, #0xA0
join:
    add r0, r0, r2
    mov r1, #0x80000000
    mov r1, r1, lsr r2
    ldr r2, [r3]
    bic r2, r2, r1
    str r2, [r3]
    bx lr
}

asm void OS_ReleaseLockID(u16 lockID)
{
    ldr r3, =HW_LOCK_ID_FLAG_SUB
    cmp r0, #0xA0
    addpl r3, r3, #4
    subpl r0, r0, #0xA0
    submi r0, r0, #0x80
    mov r1, #0x80000000
    mov r1, r1, lsr r0
    ldr r2, [r3]
    orr r2, r2, r1
    str r2, [r3]
    bx lr
}
