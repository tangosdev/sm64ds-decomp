/* wl_tx queue-control candidate.
 * Prototype production candidate: genuine C consolidated from the matched singleton rows.
 */

extern int *dat_0380FFF4;
extern unsigned short unk_27D6A7C[];
extern int fn_02380884(int);                              /* OS_DisableIrqMask */
extern int fn_023808C0(int);                              /* OS_EnableIrqMask */
extern int fn_02394B80(int *node);                        /* GetHeapBufNextAdrs */
extern void fn_0239AAA8(unsigned short *arg);             /* CAM_DecFrameCount */
extern unsigned int fn_0239AD50(unsigned short *arg);     /* CAM_Search */
extern void fn_0239D638();                             /* IssueMaDataConfirm */
extern int fn_0239A650(int);                              /* CAM_ClrTIMElementBitmap */
extern void fn_023A07BC(unsigned int arg);                /* TxqPri */
extern void fn_02399B30(void);                            /* WlIntrMpEndTask */

void fn_0239F7F8(unsigned int which, unsigned int flag);
void fn_0239F890(void);
void fn_0239F948(unsigned short *arg);
void fn_0239F9AC(unsigned int index);
int fn_0239FA98(int a1);
int fn_0239FB20(int a1);
int fn_0239FB90(void);
int fn_0239FC40(void);
int fn_0239FC90(void);
int fn_0239FCD4(int a1);
void fn_0239FD44(int a1, int a2);


/* ---- member 0x0239FD44 ---- */

void fn_0239FD44(int a1, int a2) {
    ++*(int *)(*(char **)0x0380FFF4 + 0x508);
    fn_0239D638(*(char **)0x0380FFF4 + 0x170, a1 - 16);
    *(unsigned short *)(*(char **)0x0380FFF4 + 0x40C) = 0;
    if ((((unsigned)*(unsigned short *)((char *)*(void **)(*(char **)0x0380FFF4 + 0x414) + 0xC) << 18) >> 31) == 0) {
        *(volatile unsigned short *)0x48080AC = 8;
        *(volatile unsigned short *)0x48080AE = 5;
        if (a2 != 0) {
            if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x16C) != 0)
                fn_023A07BC(1);
            if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x160) != 0)
                fn_023A07BC(0);
        }
    }
    if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x178) != 0) {
        if (a2 != 0)
            fn_023A07BC(2);
    } else {
        fn_0239A650(0);
    }
}


/* ---- member 0x0239FCD4 ---- */

int fn_0239FCD4(int a1)
{
    unsigned short v = *(unsigned short *)(*(int *)(a1 + 8) + 4) & 0xFF;
    if (v == 0)
        ++*(int *)((int)dat_0380FFF4 + 0x560);
    else
        *(int *)((int)dat_0380FFF4 + 0x55C) += v;
    ++*(unsigned short *)(a1 + 4);
    *(unsigned short *)a1 = 0;
    return a1;
}


/* ---- member 0x0239FC90 ---- */

int fn_0239FC90(void)
{
    int v0 = (int)dat_0380FFF4 + 0x3E4;
    int v1 = fn_02380884(0x1000000);
    *(unsigned short *)0x48080B4 = 0xC0;
    *(unsigned short *)(v0 + 0x50) = 0;
    *(unsigned short *)(v0 + 0x64) = 0;
    return fn_023808C0(v1);
}


/* ---- member 0x0239FC40 ---- */

int fn_0239FC40(void)
{
    int v0 = fn_02380884(0x1000000);
    *(unsigned short *)0x48080B4 = 2;
    if (((unsigned short *)((int)dat_0380FFF4 + 0x400))[0x10] != 0)
        fn_02399B30();
    return fn_023808C0(v0);
}


/* ---- member 0x0239FB90 ---- */

int fn_0239FB90(void)
{
    unsigned short *v0 = (unsigned short *)((int)dat_0380FFF4 + 0x3E4);
    int v1 = fn_02380884(0x1000000);
    if (((unsigned short *)((int)dat_0380FFF4 + 0x300))[0xA] == 1) {
        *(unsigned short *)0x48080B4 = 9;
        if (v0[20] != 0)
            fn_0239FB20(2);
        fn_0239F7F8(2, 1);
    } else {
        *(unsigned short *)0x48080B4 = 1;
    }
    if (*v0 != 0)
        fn_0239FB20(0);
    fn_0239F7F8(0, 1);
    return fn_023808C0(v1);
}


/* ---- member 0x0239FB20 ---- */

typedef int (*HandlerFn)(void *, int);
int fn_0239FB20(int a1) {
    char *dev = (char *)dat_0380FFF4;
    char *base = dev + 0x3E4;
    int off = a1 * 20;
    char *e = base + off;
    unsigned short v = *(unsigned short *)(base + off);
    if (v == 0)
        return v;
    {
        void *p8 = *(void **)(e + 8);
        unsigned short w = *(unsigned short *)p8;
        if (w == 0) {
            *(unsigned short *)((char *)*(void **)(e + 0xC) + 8) = 2;
        } else {
            *(unsigned short *)((char *)*(void **)(e + 0xC) + 8) = w;
        }
        return ((HandlerFn)*(void **)(e + 0x10))(*(void **)(e + 0xC), 0);
    }
}


/* ---- member 0x0239FA98 ---- */

int fn_0239FA98(int a1)
{
    int v3;
    int v2 = 20 * a1;
    v3 = (int)dat_0380FFF4 + 0x3E4 + v2;
    int v4 = fn_02380884(0x1000000);
    *(unsigned short *)0x48080B4 = unk_27D6A7C[a1];
    if (((unsigned short *)((int)dat_0380FFF4 + v2 + 0x300))[0x72] != 0) {
        int v5 = *(int *)(v3 + 0xC);
        if ((*(unsigned short *)(v5 + 0x14) & 0x4000) == 0)
            *(unsigned short *)(v5 + 0xC) = *(unsigned short *)(*(int *)(v3 + 8) + 4);
    }
    return fn_023808C0(v4);
}


/* ---- member 0x0239F9AC ---- */

void fn_0239F9AC(unsigned int index) {
    int *node;
    char **pp;
    unsigned int flag;
    unsigned int i;
    unsigned int wide;
    unsigned int scaled;
    int next;
    char *entry;
    int one;
    char *base;

    pp = (char **)0x0380FFF4;
    base = *pp;
    flag = 0;
    if (*(unsigned short *)(*(int *)(base + 0x2E0) + index * 0x1C + 0x16) == 0)
        return;
    i = flag;
    one = 1;
    for (; i < 3; i = i + 2) {
        scaled = i * 0xC;
        node = *(int **)(*pp + scaled + 0x158);
        if (node == (int *)-1)
            continue;
        wide = i * 0x14;
        do {
            next = fn_02394B80(node);
            entry = (char *)node + 0x10;
            if (*(unsigned short *)(entry + 2) == index
                && entry != *(char **)(wide + (unsigned int)*pp + 0x3F0)) {
                *(unsigned short *)(entry + 8) = 2;
                fn_0239AAA8((unsigned short *)entry);
                fn_0239D638(*pp + 0x158 + scaled, node);
                if (flag == 0)
                    flag = one;
            }
            node = (int *)next;
        } while (node != (int *)-1);
    }
}


/* ---- member 0x0239F948 ---- */

void fn_0239F948(unsigned short *arg) {
    char **pp;
    unsigned int i;
    unsigned int found;

    if ((arg[0] & 1) != 0) {
        i = 1;
        pp = (char **)0x0380FFF4;
        while (i < *(unsigned short *)(*pp + 0x200 + 0xE6)) {
            fn_0239F9AC(i);
            i = i + 1;
        }
    } else {
        found = fn_0239AD50(arg);
        if (found != 0xFF)
            fn_0239F9AC(found);
    }
}


/* ---- member 0x0239F890 ---- */

void fn_0239F890(void) {
    unsigned int mode;

    mode = *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x14);
    switch (mode) {
    case 1:
        fn_0239F7F8(0, 1);
        fn_0239F7F8(1, 0);
        fn_0239F7F8(2, 1);
        break;
    case 2:
    case 3:
        fn_0239F7F8(0, 1);
        fn_0239F7F8(1, 0);
        fn_0239F7F8(2, 0);
        break;
    default:
        fn_0239F7F8(0, 0);
        fn_0239F7F8(1, 0);
        fn_0239F7F8(2, 0);
        break;
    }
}


/* ---- member 0x0239F7F8 ---- */

void fn_0239F7F8(unsigned int which, unsigned int flag) {
    unsigned int scaled;
    int *node;
    int next;
    unsigned short *entry;

    scaled = which * 0xC;
    node = *(int **)(*(char * volatile *)0x0380FFF4 + scaled + 0x158);
    if (node != (int *)-1) {
        do {
            next = fn_02394B80(node);
            entry = (unsigned short *)((char *)node + 0x10);
            if (which != 2)
                fn_0239AAA8(entry);
            entry[4] = 2;
            if (flag != 0)
                fn_0239D638(*(char * volatile *)0x0380FFF4 + 0x158 + scaled, node);
            node = (int *)next;
        } while (node != (int *)-1);
    }
}
