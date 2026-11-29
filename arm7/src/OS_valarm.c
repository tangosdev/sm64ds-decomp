/* OS vcount alarms (ARM7). */

extern int unk_3806FF0[];
extern unsigned short unk_3806FEC;

extern int fn_02380884(int a1);
extern int fn_023808C0(int a1);
extern int fn_02380978(int a1, int a2);
extern int fn_02382AC4(void);
extern int fn_02382AD8(int a1);
extern void fn_02382B38(void);

int fn_02382A80(int a1);
int fn_02382A0C(int *a1);
int fn_023829C0(void);
unsigned fn_023829B0(void);
int *fn_0238299C(int *a1);
void fn_023828BC(int *a1);
int fn_02382874(int *a1);
int fn_02382810(int *a1, int a2, int a3, int a4);
int fn_023827AC(int *a1, int a2, int a3, int a4, int a5);
int fn_02382724(int *a1);
int fn_023825E4(void);
int *fn_023825DC(int *a1, int a2);
int fn_02382568(int result);
void fn_02382558(void);

/* 0x02382558 */
asm void fn_02382558(void) {
    stmfd sp!, {lr}
    bl fn_023825E4
    ldmfd sp!, {lr}
    bx lr
}

/* 0x02382A80 */
int fn_02382A80(int a1) {
    while (a1 < 0)
        a1 += 0x107;
    while (a1 >= 0x107)
        a1 -= 0x107;
    return a1;
}

/* 0x02382A0C */
int fn_02382A0C(int *a1) {
    short *h = (short *)a1;
    int io = *(volatile short *)0x4000006;
    int s;
    fn_02382A80(h[6] - io);
    fn_02380978(4, (int)fn_02382558);
    s = h[6];
    *(volatile unsigned short *)0x4000004 = (unsigned short)(
        (*(volatile unsigned short *)0x4000004 & 0x3F)
        | (unsigned)((s & 0xFF) << 8)
        | (unsigned)((s & 0x100) >> 1));
    {
        unsigned d2 = *(volatile unsigned short *)0x4000004;
        *(volatile unsigned short *)0x4000004 = (unsigned short)(d2 | 0x20);
    }
    return fn_023808C0(4);
}

/* 0x023829C0 */
int fn_023829C0(void) {
    if (unk_3806FEC == 0) {
        unk_3806FEC = 1;
        unk_3806FF0[0] = 0;
        unk_3806FF0[1] = 0;
        return fn_02380884(4);
    }
    return (int)&unk_3806FEC;
}

/* 0x023829B0 */
unsigned fn_023829B0(void) {
    return unk_3806FEC;
}

/* 0x0238299C */
int *fn_0238299C(int *a1) {
    a1[0] = 0;
    a1[2] = 0;
    a1[7] = 0;
    return a1;
}

/* 0x023828BC */
void fn_023828BC(int *a1) {
    unsigned v2 = *(volatile unsigned short *)0x4000006;
    int *i;
    int v4;
    for (i = (int *)unk_3806FF0[0]; i != 0; ) {
        v4 = fn_02382A80(((short *)a1)[6] - (int)v2);
        {
            int less = v4 < fn_02382A80(((short *)i)[6] - (int)v2);
            if (less == 0)
                goto adv;
        }
        a1[4] = i[4];
        i[4] = (int)a1;
        a1[5] = (int)i;
        {
            int *nx = (int *)a1[4];
            if (nx != 0) {
                nx[5] = (int)a1;
                goto end;
            }
        }
        unk_3806FF0[0] = (int)a1;
        fn_02382A0C(a1);
        goto end;
    adv:
        i = (int *)i[5];
    }
    {
        int *v6;
        a1[5] = 0;
        v6 = (int *)unk_3806FF0[1];
        unk_3806FF0[1] = (int)a1;
        a1[4] = (int)v6;
        if (v6 != 0) {
            v6[5] = (int)a1;
            goto end;
        } else {
            unk_3806FF0[1] = (int)a1;
            unk_3806FF0[0] = (int)a1;
            fn_02382A0C(a1);
        }
    }
end: ;
}

/* 0x02382874 */
int fn_02382874(int *a1) {
    int *v2;
    a1[5] = 0;
    v2 = (int *)unk_3806FF0[1];
    unk_3806FF0[1] = (int)a1;
    a1[4] = (int)v2;
    if (v2 != 0) {
        v2[5] = (int)a1;
    } else {
        unk_3806FF0[1] = (int)a1;
        unk_3806FF0[0] = (int)a1;
        return fn_02382A0C(a1);
    }
    return (int)a1;
}

/* 0x02382810 */
int fn_02382810(int *a1, int a2, int a3, int a4) {
    int v;
    if (a1 == 0 || *a1 != 0)
        fn_02382B38();
    v = fn_02382AC4();
    a1[6] = 0;
    ((short *)a1)[6] = (short)a2;
    ((short *)a1)[7] = 10;
    a1[0] = a3;
    a1[1] = a4;
    fn_023828BC(a1);
    return fn_02382AD8(v);
}

/* 0x023827AC */
int fn_023827AC(int *a1, int a2, int a3, int a4, int a5) {
    int v;
    if (a1 == 0 || *a1 != 0)
        fn_02382B38();
    v = fn_02382AC4();
    a1[6] = 1;
    ((short *)a1)[6] = (short)a2;
    ((short *)a1)[7] = (short)a3;
    a1[0] = a4;
    a1[1] = a5;
    fn_023828BC(a1);
    return fn_02382AD8(v);
}

/* 0x02382724 */
int fn_02382724(int *a1) {
    int v3 = fn_02382AC4();
    if (a1[0] == 0)
        return fn_02382AD8(v3);
    {
        int *v5 = (int *)a1[5];
        if (v5 == 0)
            unk_3806FF0[1] = a1[4];
        else
            v5[4] = a1[4];
        {
            int *v6 = (int *)a1[4];
            if (v6 != 0)
                v6[5] = (int)v5;
            else {
                unk_3806FF0[0] = (int)v5;
                if (v5 != 0)
                    fn_02382A0C(v5);
            }
        }
    }
    a1[0] = 0;
    return fn_02382AD8(v3);
}

/* 0x023825E4 */
int fn_023825E4(void) {
    volatile unsigned short *v0;
    int result;
    int *v2;
    int *v3;
    int v4;
    int v5;
    int *v6;
    int v7;
    int *v8;
    fn_02380884(4);
    *(volatile unsigned short *)0x4000004 &= ~0x20u;
    *(volatile int *)0x380FFF8 |= 4;
    v0 = (volatile unsigned short *)0x4000006;
    result = *v0;
    v2 = unk_3806FF0;
    v3 = (int *)*v2;
    if (v3 != 0) {
        while (1) {
            v4 = v3[5];
            *v2 = v4;
            if (v4 == 0)
                v2[1] = 0;
            else
                ((int *)v4)[4] = 0;
            v5 = v3[0];
            v3[0] = 0;
            if (v5 != 0)
                ((void (*)(int))v5)(v3[1]);
            v3[7] = 1;
            if (v3[6] != 0) {
                v3[0] = v5;
                fn_02382874(v3);
            }
            v6 = (int *)*v2;
            if (v6 == 0)
                break;
            if (v6[7] != 0)
                break;
            v7 = fn_02382A80((int)*v0 - (int)((short *)v6)[6]);
            v6 = (int *)*v2;
            if (v7 < (int)((short *)v6)[7]
                && fn_02382A80((int)((short *)v6)[6] - (int)((short *)v3)[6])
                    <= (int)((short *)v6)[7]) {
                v3 = v6;
                continue;
            }
            break;
        }
        if (v6 != 0)
            fn_02382A0C(v6);
        v8 = (int *)unk_3806FF0[0];
        result = 0;
        while (v8 != 0) {
            v8[7] = 0;
            v8 = (int *)v8[5];
        }
    }
    return result;
}

/* 0x023825DC */
int *fn_023825DC(int *a1, int a2) {
    a1[2] = a2;
    return a1;
}

/* 0x02382568 */
int fn_02382568(int result) {
    int v1 = result;
    if (result != 0) {
        int v2 = fn_02382AC4();
        int *v3;
        int *v4;
        int z = 0;
        for (v3 = *(int **)unk_3806FF0, v4 = v3 != 0 ? (int *)v3[5] : 0;
             v3 != 0;
             v3 = v4, v4 = v4 != 0 ? (int *)v4[5] : (int *)z) {
            if (v3[2] == v1)
                fn_02382724(v3);
        }
        return fn_02382AD8(v2);
    }
    return result;
}
