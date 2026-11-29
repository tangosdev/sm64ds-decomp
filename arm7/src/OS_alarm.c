/* OS alarms (ARM7). */

extern int dword_3806FE4[2];
extern unsigned short word_3806FE0;

extern unsigned long long fn_02381EB0(void);
extern void fn_02381E94(int);
extern void *fn_0238092C(int a1, int a2, int a3);
extern int fn_02380884(int);
extern int fn_023808C0(int a1);
extern unsigned long long fn_0238D38C(unsigned, unsigned, unsigned, unsigned);
extern void fn_02382B38(void);
extern int fn_02382AC4(void);
extern int fn_02382AD8(int);

struct S12 { int a, b, c; long long v; };

int fn_023824BC(int a1);
int fn_0238246C(void);
unsigned fn_0238245C(void);
int *fn_0238244C(int *a1);
int *fn_0238231C(int *a1, long long st);
int fn_023822A8(int *a1, unsigned long long stamp, int a4, int a5);
int fn_0238222C(int *a1, int a2, int a3, int a4, int a5, int a6, int a7);
int fn_0238219C(int *a1);
int fn_0238209C(void);
void fn_0238208C(void);

/* 0x023824BC */
int fn_023824BC(int a1) {
    unsigned long long v2;
    long long v3;
    unsigned int v4;

    v2 = fn_02381EB0();
    *(unsigned short *)0x4000106 = 0;
    v3 = ((struct S12 *)a1)->v - v2;
    fn_0238092C(1, (int)fn_0238208C, 0);
    v4 = 0;
    if (v3 - v4 < 0)
        v4 = 0xFFFE;
    else if (v3 < 0x10000)
        v4 = (unsigned short)~(unsigned)v3;
    *(unsigned short *)0x4000104 = (unsigned short)v4;
    *(unsigned short *)0x4000106 = 0xC1;
    return fn_023808C0(16);
}

/* 0x0238246C */
int fn_0238246C(void) {
    unsigned r = word_3806FE0;
    if (r == 0) {
        word_3806FE0 = 1;
        fn_02381E94(1);
        dword_3806FE4[0] = 0;
        dword_3806FE4[1] = 0;
        return fn_02380884(16);
    }
    return r;
}

/* 0x0238245C */
unsigned fn_0238245C(void) {
    return word_3806FE0;
}

/* 0x0238244C */
int *fn_0238244C(int *a1) {
    *a1 = 0;
    a1[2] = 0;
    return a1;
}

/* 0x0238231C */
int *fn_0238231C(int *a1, long long st) {
    if (*(unsigned long long *)((int *)a1 + 7) != 0) {
        unsigned long long v6 = fn_02381EB0();
        st = *(unsigned long long *)((int *)a1 + 9);
        if (st < v6) {
            unsigned long long vv = *(unsigned long long *)((int *)a1 + 7);
            unsigned long long d = v6 - st;
            unsigned long long w = fn_0238D38C((unsigned)d, (unsigned)(d >> 32), (unsigned)vv, (unsigned)(vv >> 32));
            w += 1;
            st += vv * w;
        }
    }
    a1[3] = (unsigned)st;
    a1[4] = (unsigned)(st >> 32);
    {
        int *i;
        int zero = 0;
        for (i = (int *)dword_3806FE4[0]; i != 0; i = (int *)((int *)i)[6]) {
            unsigned long long m = *(unsigned long long *)((int *)i + 3);
            long long dd = (long long)(st - m);
            if (dd - zero < 0) {
                a1[5] = ((int *)i)[5];
                ((int *)i)[5] = (int)a1;
                a1[6] = (int)i;
                {
                    int *r = (int *)a1[5];
                    if (r != 0) {
                        r[6] = (int)a1;
                        return r;
                    } else {
                        dword_3806FE4[0] = (int)a1;
                        return (int *)fn_023824BC((int)a1);
                    }
                }
            }
        }
        {
            int v12;
            a1[6] = 0;
            v12 = dword_3806FE4[1];
            dword_3806FE4[1] = (int)a1;
            a1[5] = v12;
            if (v12 != 0) {
                *(int *)(v12 + 24) = (int)a1;
                return (int *)dword_3806FE4;
            } else {
                dword_3806FE4[1] = (int)a1;
                dword_3806FE4[0] = (int)a1;
                return (int *)fn_023824BC((int)a1);
            }
        }
    }
}

/* 0x023822A8 */
int fn_023822A8(int *a1, unsigned long long stamp, int a4, int a5) {
    int lock;
    if (a1 == 0 || *a1 != 0)
        fn_02382B38();
    lock = fn_02382AC4();
    a1[7] = 0;
    a1[8] = 0;
    *a1 = a4;
    a1[1] = a5;
    fn_0238231C(a1, fn_02381EB0() + stamp);
    return fn_02382AD8(lock);
}

/* 0x0238222C */
int fn_0238222C(int *a1, int a2, int a3, int a4, int a5, int a6, int a7) {
    int t5 = a5;
    int v11;
    if (a1 == 0 || (t5 = a5, *a1 != 0))
        fn_02382B38();
    v11 = fn_02382AC4();
    a1[7] = a4;
    a1[8] = t5;
    a1[9] = a2;
    a1[10] = a3;
    *a1 = a6;
    a1[1] = a7;
    fn_0238231C(a1, 0);
    return fn_02382AD8(v11);
}

/* 0x0238219C */
int fn_0238219C(int *a1) {
    int v3 = fn_02382AC4();
    if (*a1 == 0)
        return fn_02382AD8(v3);
    {
        int v5 = a1[6];
        if (v5 == 0)
            dword_3806FE4[1] = a1[5];
        else
            *(int *)(v5 + 20) = a1[5];
        {
            int v6 = a1[5];
            if (v6 != 0) {
                *(int *)(v6 + 24) = v5;
            } else {
                dword_3806FE4[0] = v5;
                if (v5 != 0)
                    fn_023824BC(v5);
            }
        }
        a1[0] = 0;
        a1[7] = 0;
        a1[8] = 0;
        return fn_02382AD8(v3);
    }
}

/* 0x0238209C */
int fn_0238209C(void) {
    unsigned long long v0;
    *(volatile unsigned short *)0x4000106 = 0;
    fn_02380884(16);
    *(int *)0x0380FFF8 |= 0x10;
    v0 = fn_02381EB0();
    {
        int *v2 = (int *)dword_3806FE4[0];
        int *v1 = dword_3806FE4;
        if (v2 == 0)
            return (int)v0;
    if (v0 < *(unsigned long long *)(v2 + 3))
        return fn_023824BC((int)v2);
    {
        int v3 = v2[6];
        v1[0] = v3;
        if (v3 == 0)
            v1[1] = 0;
        else
            *(int *)(v3 + 20) = 0;
        {
            int v4 = *v2;
            if (*(unsigned long long *)(v2 + 7) == 0)
                *v2 = 0;
            if (v4 != 0)
                ((void (*)(int))v4)(v2[1]);
            if (*(unsigned long long *)(v2 + 7) != 0) {
                *v2 = v4;
                fn_0238231C(v2, 0);
            }
        }
        {
            int h = dword_3806FE4[0];
            if (h != 0)
                return fn_023824BC(h);
            return h;
        }
    }
    }
}

/* 0x0238208C */
asm void fn_0238208C(void) {
    stmfd sp!, {lr}
    bl fn_0238209C
    ldmfd sp!, {lr}
    bx lr
}
