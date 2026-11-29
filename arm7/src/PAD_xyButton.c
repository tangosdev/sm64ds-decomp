/* PAD XY button sampling (ARM7). */

extern int dword_3807084;
extern int unk_3807088[];

extern int fn_02381FE8(void);
extern unsigned fn_0238245C(void);
extern int *fn_0238244C(int *);
extern long long fn_02381EB0(void);
extern void fn_0238222C(int *, long long, long long, void *(*)(void), int);
extern int fn_02383210(int);

int fn_0238328C(int a1);
void *fn_0238324C(void);

/* 0x0238328C */
int fn_0238328C(int a1) {
    long long tick;
    if (fn_02381FE8() != 0 && fn_0238245C() != 0)
        goto cont;
    return 0;
cont:
    if (dword_3807084 != 0)
        return 0;
    fn_0238244C(unk_3807088);
    tick = fn_02381EB0();
    fn_0238222C(unk_3807088, tick + 0x82E, 0x82E, fn_0238324C, 0);
    dword_3807084 = 1;
    return 1;
}

/* 0x0238324C */
void *fn_0238324C(void) {
    int v0 = 0;
    unsigned short reg;
    fn_02383210(0x8000);
    reg = *(volatile unsigned short *)0x4000136;
    if ((reg & 0x80) != 0)
        v0 = 0x8000;
    *(volatile unsigned short *)0x27FFFA8 = v0 | ((reg & 0xB) << 10);
    return (void *)0x27FFFA8;
}
