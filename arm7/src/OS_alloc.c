/* OS heap allocation (ARM7). */

/* Per-arena heap-list heads (coined name; 9 arena slots tile to OSi_TimerReserved). */
static int *OSi_HeapListHeads[9];
#define unk_3806FA8 OSi_HeapListHeads
extern int OS_DisableInterrupts(void);
extern int OS_RestoreInterrupts(int);

int *DLAddFront(int *a1, int *a2);
int DLExtract(int a1, int *a2);
int *DLInsert(int *result, int *a2);
int *OS_AllocFromHeap(int a1, int a2, int a3);
int OS_FreeToHeap(int a1, int a2, int a3);
int OS_SetCurrentHeap(int a1, int a2);
int OS_InitAlloc(int a1, int *a2, int a3, int a4);
int OS_CreateHeap(int a1, int a2, int a3);

/* 0x02381E78 */
int *DLAddFront(int *a1, int *a2) {
    a2[1] = (int)a1;
    *a2 = 0;
    if (a1 != 0)
        *a1 = (int)a2;
    return a2;
}

/* 0x02381E50 */
int DLExtract(int a1, int *a2) {
    int *v2 = (int *)a2[1];
    if (v2 != 0)
        *v2 = *a2;
    if (*a2 == 0)
        return a2[1];
    *(int *)(*a2 + 4) = a2[1];
    return a1;
}

/* 0x02381D94 */
int *DLInsert(int *result, int *a2) {
    int *v3;
    int *v2;
    v2 = result;
    v3 = 0;
    while (v2 != 0) {
        if (a2 <= v2)
            break;
        v3 = v2;
        v2 = (int *)v2[1];
    }
    a2[1] = (int)v2;
    *a2 = (int)v3;
    if (v2 != 0) {
        *v2 = (int)a2;
        if ((int *)((char *)a2 + a2[2]) == v2) {
            a2[2] += v2[2];
            v2 = (int *)v2[1];
            a2[1] = (int)v2;
            if (v2 != 0)
                *v2 = (int)a2;
        }
    }
    if (v3 != 0) {
        v3[1] = (int)a2;
        if ((int *)((char *)v3 + v3[2]) == a2) {
            v3[2] += a2[2];
            v3[1] = (int)v2;
            if (v2 != 0)
                *v2 = (int)v3;
        }
    } else {
        return a2;
    }
    return result;
}

/* 0x02381C7C */
int *OS_AllocFromHeap(int a1, int a2, int a3) {
    int v10;
    int *i;
    int v6;
    int *v8;
    int *head;
    v6 = OS_DisableInterrupts();
    v8 = unk_3806FA8[a1];
    if (v8 == 0) {
        OS_RestoreInterrupts(v6);
        return 0;
    }
    if (a2 < 0)
        a2 = *v8;
    v10 = v8[4] + 12 * a2;
    a3 = ((int)&((char *)a3)[32] + 31) & ~0x1f;
    head = *(int **)(v10 + 4);
    i = head;
    while (i != 0) {
        if (a3 <= i[2])
            break;
        i = (int *)i[1];
    }
    if (i == 0) {
        OS_RestoreInterrupts(v6);
        return 0;
    }
    {
        unsigned int v13 = i[2] - a3;
        if (v13 < 0x40) {
            *(int *)(v10 + 4) = (int)DLExtract((int)head, i);
        } else {
            int *v14;
            int *v15;
            i[2] = a3;
            v14 = (int *)((char *)i + a3);
            v14[2] = v13;
            *(int *)((char *)i + a3) = i[0];
            v14[1] = i[1];
            v15 = *(int **)((char *)i + a3 + 4);
            if (v15 != 0)
                *v15 = (int)v14;
            if (*v14 != 0)
                *(int *)(*v14 + 4) = (int)v14;
            else
                *(int *)(v10 + 4) = (int)v14;
        }
        *(int *)(v10 + 8) = (int)DLAddFront(*(int **)(v10 + 8), i);
        OS_RestoreInterrupts(v6);
        return i + 8;
    }
}

/* 0x02381C08 */
int OS_FreeToHeap(int a1, int a2, int a3) {
    int v8;
    int *v7;
    int v6;
    v6 = OS_DisableInterrupts();
    v7 = unk_3806FA8[a1];
    if (a2 < 0)
        a2 = *v7;
    v8 = a3 - 32;
    a1 = v7[4] + 12 * a2;
    *(int *)(a1 + 8) = DLExtract(*(int *)(a1 + 8), (int *)v8);
    *(int *)(a1 + 4) = (int)DLInsert(*(int **)(a1 + 4), (int *)v8);
    return OS_RestoreInterrupts(v6);
}

/* 0x02381BCC */
int OS_SetCurrentHeap(int a1, int a2) {
    int v4 = OS_DisableInterrupts();
    int *v5 = unk_3806FA8[a1];
    int v6 = *v5;
    *v5 = a2;
    OS_RestoreInterrupts(v4);
    return v6;
}

/* 0x02381B24 */
int OS_InitAlloc(int a1, int *a2, int a3, int a4) {
    int v8 = OS_DisableInterrupts();
    int i;
    int v;
    unk_3806FA8[a1] = a2;
    v = 12 * a4;
    a2[4] = (int)(a2 + 5);
    a2[1] = a4;
    for (i = 0; i < a2[1]; ++i) {
        int *v10 = (int *)(a2[4] + 12 * i);
        *v10 = -1;
        v10[2] = 0;
        v10[1] = v10[2];
    }
    *a2 = -1;
    a2[2] = (a2[4] + v + 31) & ~0x1f;
    a2[3] = a3 & ~0x1f;
    OS_RestoreInterrupts(v8);
    return a2[2];
}

/* 0x02381A7C */
int OS_CreateHeap(int a1, int a2, int a3) {
    int v6 = OS_DisableInterrupts();
    int *v7 = unk_3806FA8[a1];
    int *v8 = (int *)((a2 + 31) & ~0x1f);
    int v9 = a3 & ~0x1f;
    int n;
    for (a1 = 0, n = v7[1]; a1 < n; ++a1) {
        int *v11 = (int *)(v7[4] + 12 * a1);
        if (*v11 < 0) {
            *v11 = v9 - (int)v8;
            *v8 = 0;
            v8[1] = 0;
            v8[2] = *v11;
            v11[1] = (int)v8;
            v11[2] = 0;
            OS_RestoreInterrupts(v6);
            return a1;
        }
    }
    OS_RestoreInterrupts(v6);
    return -1;
}

