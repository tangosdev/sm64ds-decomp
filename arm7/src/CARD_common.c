/* CARD common control-block setup and command-list insertion. */

extern int fn_02381110(int *, int, int, int *, int, int);
extern int fn_02380FAC(int);
extern int fn_023830C8(int, void *);
extern int fn_02382AC4(void);
extern void fn_02382AD8(int prev);
extern void fn_02380E10(void *p, int v);
extern int dword_38087A0[];
extern int unk_38087A0[];
extern int unk_38087E0[];
extern int dword_3808D80;
extern void fn_023872F0(void);
extern void fn_02387410(void);

int fn_02387264(void);
int fn_0238721C(int la);

/* 0x02387264 */
int fn_02387264(void) {
    int *v0 = dword_38087A0;
    v0[3] = -3;
    {
        int z = 0;
        v0[4] = z;
        v0[6] = z;
        v0[0] = z;
        v0[2] = z;
        *(unsigned short *)((char *)v0 + 0x14) = z;
        *(unsigned short *)((char *)v0 + 0xBC) = z;
        v0[15] = 4;
        fn_02381110(unk_38087E0, (int)fn_023872F0, z, &dword_3808D80, 1024, v0[15]);
    }
    fn_02380FAC((int)unk_38087E0);
    return fn_023830C8(11, fn_02387410);
}

/* 0x0238721C */
int fn_0238721C(int la) {
    volatile int *base = (volatile int *)((int)unk_38087A0 + 0);
    int prev;
    int old;

    prev = fn_02382AC4();
    old = base[15] ^ 0;
    base[15] = la;
    fn_02380E10((void *)(base + 16), base[15]);
    fn_02382AD8(prev);
    return old;
}
