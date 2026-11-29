/* OS message queues (ARM7). */

typedef struct {
    unsigned short unk_00;
    unsigned short unk_02;
    unsigned int unk_04;
    unsigned int unk_08;
    unsigned int unk_0C;
    unsigned int unk_10;
} P1_02381698;

extern int fn_02382AC4(void);
extern void fn_02382AD8(int);
extern void fn_02381050(int);
extern void fn_02380FE0(int);

P1_02381698 *fn_02381698(P1_02381698 *result, int a2, int a3);
int fn_02381600(int *obj, int value, int flags);
int fn_0238155C(int *obj, int *out, int flags);
int fn_023814E4(int *obj, int *out, int flags);

/* 0x02381698 */
P1_02381698 *fn_02381698(P1_02381698 *result, int a2, int a3) {
    result->unk_00 = 0;
    result->unk_02 = 0;
    result->unk_04 = a2;
    result->unk_08 = a3;
    result->unk_0C = 0;
    result->unk_10 = 0;
    return result;
}

/* 0x02381600 */
int fn_02381600(int *obj, int value, int flags) {
    int tok;
    int odd;
    int *countp;
    int idx;
    int *table;

    tok = fn_02382AC4();
    odd = flags & 1;
    while (*(int *)((char *)obj + 8) <= *(int *)((char *)obj + 0x10)) {
        if (odd == 0) {
            fn_02382AD8(tok);
            return 0;
        }
        fn_02381050((int)obj);
    }
    idx = (*(int *)((char *)obj + 0xC) + *(int *)((char *)obj + 0x10))
        % *(int *)((char *)obj + 8);
    table = *(int **)((char *)obj + 4);
    table[idx] = value;
    countp = (int *)((char *)obj + 0x10);
    *countp = *countp + 1;
    fn_02380FE0((int)obj + 2);
    fn_02382AD8(tok);
    return 1;
}

/* 0x0238155C */
int fn_0238155C(int *obj, int *out, int flags) {
    int tok;
    int odd;
    int cursor;
    int *countp;

    tok = fn_02382AC4();
    odd = flags & 1;
    cursor = (int)obj + 2;
    while (*(int *)((char *)obj + 0x10) == 0) {
        if (odd == 0) {
            fn_02382AD8(tok);
            return 0;
        }
        fn_02381050(cursor);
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
    fn_02380FE0((int)obj);
    fn_02382AD8(tok);
    return 1;
}

/* 0x023814E4 */
int fn_023814E4(int *obj, int *out, int flags) {
    int tok;
    int odd;
    int cursor;

    tok = fn_02382AC4();
    odd = flags & 1;
    cursor = (int)obj + 2;
    while (*(int *)((char *)obj + 0x10) == 0) {
        if (odd == 0) {
            fn_02382AD8(tok);
            return 0;
        }
        fn_02381050(cursor);
    }
    if (out != 0) {
        int *table;
        int index;

        table = *(int **)((char *)obj + 4);
        index = *(int *)((char *)obj + 0xC);
        *out = table[index];
    }
    fn_02382AD8(tok);
    return 1;
}

