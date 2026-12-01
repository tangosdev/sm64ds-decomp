/* OS mutexes (ARM7). */

typedef struct {
    char pad[96];
    int head;
} List172C;

typedef struct {
    char pad[4];
    int owner;
    int count;
} Obj17E0;

typedef struct {
    char pad[92];
    int slot;
} Cur17E0;

extern int OS_DisableInterrupts(void);
extern int OS_RestoreInterrupts(int);
extern void OS_SleepThread(int);
extern void OS_WakeupThread(int);
extern int dword_3806E60[];

int OS_InitMutex(int result);
int OS_LockMutex(int a1);
int OS_UnlockMutex(int a1);
void OSi_UnlockAllMutex(int a1);
int OSi_EnqueueTail(int result, int a2);
int OSi_DequeueItem(int result, int a2);
int OSi_DequeueHead(int *a1);

/* 0x02381874 */
int OS_InitMutex(int result) {
    *(short *)result = 0;
    *(int *)(result + 4) = 0;
    *(int *)(result + 8) = 0;
    return result;
}

/* 0x023817E0 */
int OS_LockMutex(int a1) {
    Obj17E0 *obj = (Obj17E0 *)a1;
    int saved = OS_DisableInterrupts();
    Cur17E0 *cur = (Cur17E0 *)dword_3806E60[2];
    int zero = 0;
    for (;;) {
        int owner = obj->owner;
        if (owner == 0) {
            obj->owner = (int)cur;
            ++obj->count;
            OSi_EnqueueTail((int)cur, a1);
            break;
        }
        if (owner == (int)cur) {
            ++obj->count;
            break;
        }
        cur->slot = a1;
        OS_SleepThread(a1);
        cur->slot = zero;
    }
    return OS_RestoreInterrupts(saved);
}

/* 0x0238176C */
int OS_UnlockMutex(int a1) {
    int saved = OS_DisableInterrupts();
    int cur = dword_3806E60[2];
    if (*(int *)(a1 + 4) == cur) {
        --*(int *)(a1 + 8);
        if (*((int *)a1 + 2) == 0) {
            OSi_DequeueItem(cur, a1);
            *(int *)(a1 + 4) = 0;
            OS_WakeupThread(a1);
        }
    }
    return OS_RestoreInterrupts(saved);
}

/* 0x0238172C */
void OSi_UnlockAllMutex(int a1) {
    List172C *list = (List172C *)a1;
    int zero = 0;
    while (list->head != 0) {
        int node = OSi_DequeueHead((int *)a1);
        *(int *)(node + 8) = zero;
        *(int *)(node + 4) = zero;
        OS_WakeupThread(node);
    }
}

/* 0x02381704 */
int OSi_EnqueueTail(int result, int a2) {
    int tail = *(int *)(result + 100);
    if (tail == 0)
        *(int *)(result + 96) = a2;
    else
        *(int *)(*(int *)(result + 96) + 16) = a2;
    *(int *)(a2 + 12) = tail;
    *(int *)(a2 + 16) = 0;
    *(int *)(result + 100) = a2;
    return result;
}

/* 0x023816E0 */
int OSi_DequeueItem(int result, int a2) {
    int next = *(int *)(a2 + 16);
    int prev = *(int *)(a2 + 12);
    if (next == 0)
        *(int *)(result + 100) = prev;
    else
        *(int *)(next + 12) = prev;
    if (prev == 0)
        *(int *)(result + 96) = next;
    else
        *(int *)(prev + 16) = next;
    return result;
}

/* 0x023816B8 */
int OSi_DequeueHead(int *a1) {
    int *node;
    int next;

    node = (int *)a1[24];
    next = node[4];
    if (next == 0)
        a1[25] = 0;
    else
        *(int *)(next + 12) = 0;
    a1[24] = next;
    return (int)node;
}

