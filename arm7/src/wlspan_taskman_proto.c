#pragma dont_inline on
#pragma opt_common_subs off



void fn_023948FC(void) {
    extern unsigned int dword_380FFF4;
    extern unsigned int unk_27D6498[];
    extern void fn_0239477C(int a1, int a2);
    unsigned char *base = *(unsigned char **)&dword_380FFF4;
    unsigned int i;
    unsigned int j;
    *(unsigned short *)(base + 16) = 0;
    *(unsigned short *)(base + 18) = 0;
    for (i = 0; i < 4; i++) {
        *(unsigned short *)(base + 2 * i + 8) = 0xFFFF;
        *(unsigned short *)(base + 2 * i) = *(unsigned short *)(base + 2 * i + 8);
    }
    for (j = 0; j < 0x16; j++) {
        *(unsigned short *)(base + 8 * j + 144) = 0xFFFF;
        *(unsigned short *)(base + 8 * j + 146) = 0;
        *(unsigned int *)(base + 8 * j + 148) = unk_27D6498[j];
    }
    fn_0239477C(3, 12);
}







void fn_0239483C(void) {
    extern int dword_380FFF4[];
    extern int fn_0238155C(int, int *, int);
    extern int fn_02394680(int *);
    extern int fn_02380884(int);
    extern void fn_023808C0(int);
    extern int fn_02394704(int);
    unsigned short *v0;
    int *pp = (int *)dword_380FFF4;
    v0 = *(unsigned short **)pp;
    int lim = 0xFFFF;
    int z = 0;
    int v5;
    v0[8] = z;
    v0[10] = z;
    while (1) {
        if (fn_0238155C(*(int *)((char *)*pp + 716), &v5, z) != 0)
            fn_02394680(&v5);
        {
            int v4 = fn_02380884(0x1000010);
            v0[9] = v0[8];
            if (v0[v0[9]] == lim) {
                v0[8]++;
                fn_023808C0(v4);
                continue;
            }
            fn_023808C0(v4);
            v0[10] = fn_02394704(v0[9]);
            ((void (*)(void))*(int *)((char *)v0 + v0[10] * 8 + 148))();
            v0[10] = lim;
        }
    }
}

#pragma opt_common_subs off
#pragma opt_propagation off




void fn_0239477C(int a1, int a2) {
    extern int dword_380FFF4;
    extern int fn_02380884(int a1);
    extern void fn_023808C0(int a1);
    extern void fn_02381600(int a1, int a2, int a3);
    unsigned short *base;
    unsigned short *rows;
    int tok;
    int off;
    unsigned char *ent;
    unsigned short prev;
    int sc;
    int zero;
    int obj;
    base = (unsigned short *)dword_380FFF4;
    rows = base + 72;
    tok = fn_02380884(0x1000010);
    off = a2 << 3;
    ent = (unsigned char *)rows + (a2 << 3);
    if (*(unsigned short *)(ent + 2) == 0) {
        *(unsigned short *)(ent + 2) = 1;
        *(unsigned short *)((unsigned char *)rows + off) = 0xFFFF;
        sc = a1 << 1;
        prev = *(unsigned short *)((unsigned char *)base + sc + 8);
        if (prev == 0xFFFF)
            *(unsigned short *)((unsigned char *)base + sc) = (unsigned short)a2;
        else
            *(unsigned short *)((unsigned char *)base + (prev << 3) + 0x90) = (unsigned short)a2;
        *(unsigned short *)((unsigned char *)(base + a1) + 8) = (unsigned short)a2;
        if (a1 < base[8])
            base[8] = (unsigned short)a1;
    }
    fn_023808C0(tok);
    if (a1 != 3 && base[9] == 3) {
        obj = *(int *)((char *)dword_380FFF4 + 0x2CC);
        zero = 0;
        fn_02381600(obj, zero, zero);
    }
}

#pragma opt_propagation off
#pragma opt_common_subs off
#pragma scheduling off



int fn_02394704(int a1) {
    extern int dword_380FFF4;
    extern int fn_02380884(int a1);
    extern void fn_023808C0(int a1);
    unsigned short *base;
    int tok;
    unsigned short cur;
    unsigned char *tbl;
    unsigned short z;
    int sh;
    unsigned short prev;
    base = (unsigned short *)dword_380FFF4;
    tok = fn_02380884(0x1000010);
    cur = base[a1];
    if (cur != 0xFFFF) {
        tbl = (unsigned char *)base + 0x90;
        z = 0;
        sh = cur << 3;
        *(unsigned short *)(tbl + (cur << 3) + 2) = z;
        prev = *(unsigned short *)(tbl + sh);
        if (prev == 0xFFFF) {
            base[a1] = 0xFFFF;
            *(unsigned short *)((unsigned char *)(base + a1) + 8) = 0xFFFF;
        } else {
            base[a1] = prev;
            *(unsigned short *)(tbl + sh) = 0xFFFF;
        }
    }
    fn_023808C0(tok);
    return cur;
}





int fn_023946C0(void) {
    extern int dword_380FFF4[];
    extern int fn_0238155C(int, int *, int);
    extern int fn_02394680(int *);
    extern int fn_0239477C(int, int);
    int v1;
    fn_0238155C(*(int *)(*(int *)dword_380FFF4 + 716), &v1, 1);
    fn_02394680(&v1);
    return fn_0239477C(3, 12);
}




int *fn_02394680(int *result) {
    extern int dword_380FFF4[];
    extern void fn_02394D08(int);
    extern int fn_0239477C(int, int);
    if (*result != 0) {
        fn_02394D08((int)(*(int **)dword_380FFF4 + 113));
        return (int *)fn_0239477C(2, 11);
    }
    return result;
}
