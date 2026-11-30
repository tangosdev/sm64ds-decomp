/* OS message queues (ARM7). */

typedef struct {
    unsigned short unk_00;
    unsigned short unk_02;
    unsigned int unk_04;
    unsigned int unk_08;
    unsigned int unk_0C;
    unsigned int unk_10;
} P1_02381698;

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int);
extern void OS_SleepThread(int);
extern void OS_WakeupThread(int);

P1_02381698 *OS_InitMessageQueue(P1_02381698 *result, int a2, int a3);
int OS_SendMessage(int *obj, int value, int flags);
int OS_ReceiveMessage(int *obj, int *out, int flags);
int OS_ReadMessage(int *obj, int *out, int flags);

/* 0x02381698 */
P1_02381698 *OS_InitMessageQueue(P1_02381698 *result, int a2, int a3) {
    result->unk_00 = 0;
    result->unk_02 = 0;
    result->unk_04 = a2;
    result->unk_08 = a3;
    result->unk_0C = 0;
    result->unk_10 = 0;
    return result;
}

/* 0x02381600 */
int OS_SendMessage(int *obj, int value, int flags) {
    int tok;
    int odd;
    int *countp;
    int idx;
    int *table;

    tok = OS_DisableInterrupts();
    odd = flags & 1;
    while (*(int *)((char *)obj + 8) <= *(int *)((char *)obj + 0x10)) {
        if (odd == 0) {
            OS_RestoreInterrupts(tok);
            return 0;
        }
        OS_SleepThread((int)obj);
    }
    idx = (*(int *)((char *)obj + 0xC) + *(int *)((char *)obj + 0x10))
        % *(int *)((char *)obj + 8);
    table = *(int **)((char *)obj + 4);
    table[idx] = value;
    countp = (int *)((char *)obj + 0x10);
    *countp = *countp + 1;
    OS_WakeupThread((int)obj + 2);
    OS_RestoreInterrupts(tok);
    return 1;
}

/* 0x0238155C */
int OS_ReceiveMessage(int *obj, int *out, int flags) {
    int tok;
    int odd;
    int cursor;
    int *countp;

    tok = OS_DisableInterrupts();
    odd = flags & 1;
    cursor = (int)obj + 2;
    while (*(int *)((char *)obj + 0x10) == 0) {
        if (odd == 0) {
            OS_RestoreInterrupts(tok);
            return 0;
        }
        OS_SleepThread(cursor);
    }
    if (out != 0) {
        int *table;
        int index;

        table = *(int **)((char *)obj + 4);
        index = *(int *)((char *)obj + 0xC);
        *out = table[index];
    }
    *(int *)((char *)obj + 0xC) =
        (*(int *)((char *)obj + 0xC) + 1) % *(int *)((char *)obj + 8);
    countp = (int *)((char *)obj + 0x10);
    *countp = *countp - 1;
    OS_WakeupThread((int)obj);
    OS_RestoreInterrupts(tok);
    return 1;
}

/* 0x023814E4 */
int OS_ReadMessage(int *obj, int *out, int flags) {
    int tok;
    int odd;
    int cursor;

    tok = OS_DisableInterrupts();
    odd = flags & 1;
    cursor = (int)obj + 2;
    while (*(int *)((char *)obj + 0x10) == 0) {
        if (odd == 0) {
            OS_RestoreInterrupts(tok);
            return 0;
        }
        OS_SleepThread(cursor);
    }
    if (out != 0) {
        int *table;
        int index;

        table = *(int **)((char *)obj + 4);
        index = *(int *)((char *)obj + 0xC);
        *out = table[index];
    }
    OS_RestoreInterrupts(tok);
    return 1;
}

