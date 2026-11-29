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

extern int fn_02382AC4(void);
extern int fn_02382AD8(int);
extern void fn_02381050(int);
extern void fn_02380FE0(int);
extern int dword_3806E60[];

int fn_02381874(int result);
int fn_023817E0(int a1);
int fn_0238176C(int a1);
void fn_0238172C(int a1);
int fn_02381704(int result, int a2);
int fn_023816E0(int result, int a2);
int fn_023816B8(int *a1);

/* 0x02381874 */
int fn_02381874(int result) {
    *(short *)result = 0;
    *(int *)(result + 4) = 0;
    *(int *)(result + 8) = 0;
    return result;
}

/* 0x023817E0 */
int fn_023817E0(int a1) {
    Obj17E0 *obj = (Obj17E0 *)a1;
    int saved = fn_02382AC4();
    Cur17E0 *cur = (Cur17E0 *)dword_3806E60[2];
    int zero = 0;
    for (;;) {
        int owner = obj->owner;
        if (owner == 0) {
            obj->owner = (int)cur;
            ++obj->count;
            fn_02381704((int)cur, a1);
            break;
        }
        if (owner == (int)cur) {
            ++obj->count;
            break;
        }
        cur->slot = a1;
        fn_02381050(a1);
        cur->slot = zero;
    }
    return fn_02382AD8(saved);
}

/* 0x0238176C */
int fn_0238176C(int a1) {
    int saved = fn_02382AC4();
    int cur = dword_3806E60[2];
    if (*(int *)(a1 + 4) == cur) {
        --*(int *)(a1 + 8);
        if (*((int *)a1 + 2) == 0) {
            fn_023816E0(cur, a1);
            *(int *)(a1 + 4) = 0;
            fn_02380FE0(a1);
        }
    }
    return fn_02382AD8(saved);
}

/* 0x0238172C */
void fn_0238172C(int a1) {
    List172C *list = (List172C *)a1;
    int zero = 0;
    while (list->head != 0) {
        int node = fn_023816B8((int *)a1);
        *(int *)(node + 8) = zero;
        *(int *)(node + 4) = zero;
        fn_02380FE0(node);
    }
}

/* 0x02381704 */
int fn_02381704(int result, int a2) {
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
int fn_023816E0(int result, int a2) {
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
int fn_023816B8(int *a1) {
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

