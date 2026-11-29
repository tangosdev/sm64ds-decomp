#pragma dont_inline on

int fn_023951A4(int *block) {
    extern char *unk_380FFF4;
    unsigned short *head;
    unsigned short *body;
    unsigned short *p;
    int one;
    body = *(unsigned short **)((char *)block + 8);
    head = body - 2;
    if (head[0] != 0xB6B8 || head[1] != 0x1D46) {
        one = 1;
        body[5] = (unsigned short)one;
        head[0] = 0xB6B8;
        head[1] = 0x1D46;
        p = *(unsigned short **)((char *)block + 8);
        p = (unsigned short *)((char *)p + 0xC);
        p[0] = 0xB6B8;
        p[1] = 0x1D46;
        {
            unsigned short *counter = (unsigned short *)(unk_380FFF4 + 0x3B2);
            *counter = (unsigned short)(*counter + 1);
        }
        return one;
    }
    return 0;
}

void fn_02395160(void) {
    volatile unsigned short *flag = (volatile unsigned short *)0x04808004;
    volatile unsigned short *poll = (volatile unsigned short *)0x04808214;
    int left;
    unsigned short s;
    *flag = 0;
    left = 16;
    goto test;
body:
    s = *poll;
    if (s == 0)
        return;
    if (s == 9)
        return;
    left = left - 1;
test:
    if (left != 0)
        goto body;
}




int fn_02395114(unsigned short *block) {
    extern char *unk_380FFF4;
    extern void fn_02395160(void);
    extern void fn_023A05A4(int a, int b);
    int value;
    unsigned short *counter;
    value = block[0];
    if (value != 0) {
        fn_02395160();
        fn_023A05A4(*(int *)((char *)block + 8), *(int *)((char *)block + 12) - 0x10);
        counter = (unsigned short *)(unk_380FFF4 + 0x3B4);
        value = *counter + 1;
        *counter = (unsigned short)value;
    }
    return value;
}








int fn_02395008(void) {
    extern char *unk_380FFF4;
    extern unsigned short half_4808004;
    extern int fn_023951A4(void *block);
    extern void fn_02395160(void);
    extern void fn_0239F228(void);
    extern int fn_02395114(void *block);
    extern void fn_0239E8C8(unsigned short value);
    char *base;
    char *blk;
    unsigned short mode;
    base = unk_380FFF4;
    blk = base + 0x3E4;
    mode = *(unsigned short *)(base + 0x314);
    switch (mode) {
    case 1:
        if (fn_023951A4(blk + 0x78) != 0) {
            fn_02395160();
            fn_0239F228();
        }
        if (fn_023951A4(blk + 0x28) != 0)
            fn_02395114(blk + 0x28);
        break;
    case 2:
        fn_023951A4(blk + 0x64);
        if (fn_023951A4(blk + 0x28) != 0) {
            if (*(unsigned short *)(blk + 0x28) != 0)
                fn_02395160();
            base = unk_380FFF4;
            fn_0239E8C8(*(unsigned short *)(base + 0x366));
            base = unk_380FFF4;
            {
                unsigned short *counter = (unsigned short *)(base + 0x3B4);
                *counter = (unsigned short)(*counter + 1);
            }
        }
        break;
    case 3:
        break;
    }
    if (fn_023951A4(blk + 0x14) != 0)
        fn_02395114(blk + 0x14);
    if (fn_023951A4(blk) != 0)
        fn_02395114(blk);
    {
        unsigned short flag = half_4808004;
        if (flag == 0) {
            flag = 1;
            half_4808004 = flag;
        }
        return flag;
    }
}





void fn_02394FC4(int bit) {
    extern char *unk_380FFF4;
    extern int fn_02380884(int key);
    extern void fn_023808C0(int token);
    extern void fn_0239477C(int a, int b);
    int token;
    unsigned short *flag;
    token = fn_02380884(0x1000000);
    flag = (unsigned short *)(unk_380FFF4 + 0x3AC);
    *flag = (unsigned short)(*flag | bit);
    fn_023808C0(token);
    fn_0239477C(2, 0x15);
}

#pragma scheduling off
#pragma opt_propagation off






void fn_02394F24(void) {
    extern char *unk_380FFF4;
    extern void *fn_02394E7C(void *list, int n);
    extern void fn_02394FC4(int bit);
    extern int fn_02380884(int key);
    extern void fn_023808C0(int token);
    extern void fn_0239AE84(void *list, void *node);
    char *base = unk_380FFF4;
    void *node;
    int token;
    unsigned short flag;
    if (*(unsigned short *)(base + 0x300 + 0xAC) == 0)
        return;
    node = fn_02394E7C(base + 0x14C, 0x12);
    if (node == 0) {
        fn_02394FC4(1);
        return;
    }
    ((unsigned short *)node)[6] = 0x186;
    ((unsigned short *)node)[7] = 1;
    token = fn_02380884(0x1000000);
    {
        char **pp;
        int zero;
        pp = &unk_380FFF4;
        flag = *(unsigned short *)(*pp + 0x300 + 0xAC);
        ((unsigned short *)node)[8] = flag;
        zero = 0;
        *(unsigned short *)(*pp + 0x300 + 0xAC) = (unsigned short)zero;
    }
    fn_023808C0(token);
    fn_0239AE84(unk_380FFF4 + 0x14C, node);
}
