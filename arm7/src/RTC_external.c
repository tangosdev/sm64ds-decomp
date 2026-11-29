/* RTC external thread, PXI interface, and initialization (ARM7). */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct RtcStatus1 {
    u16 reset:1;
    u16 hour24:1;
    u16 unused2:2;
    u16 alarm1Flag:1;
    u16 alarm2Flag:1;
    u16 lowVoltage:1;
    u16 powerLost:1;
    u16 unused8:8;
} RtcStatus1;

typedef struct RtcStatus2 {
    u16 alarm1Mode:4;
    u16 unused4:2;
    u16 alarm2Enable:1;
    u16 testMode:1;
    u16 unused8:8;
} RtcStatus2;

typedef struct {
    u16 b0:1;
    u16 b1:1;
    u16 b2:1;
    u16 b3:1;
    u16 b4:1;
    u16 b5:1;
    u16 b6:1;
    u16 b7:1;
    u16 rest:8;
} RtcStatusBits;

typedef union {
    u16 h;
    RtcStatusBits b;
} RtcStatusWord;

struct ChWord {
    unsigned int lo:8;
    unsigned int mode:6;
    unsigned int en:1;
    unsigned int hi:17;
};

struct Nib {
    u16 lo:4;
    short hi:12;
};

extern int unk_3809520[];
extern unsigned short unk_3809620[];
extern unsigned short word_380951C;
extern int unk_3809534;
extern int unk_3809544;
extern unsigned short unk_3809720[];
extern int unk_38096C4;
extern int unk_3809840;
extern int dword_38096BC;
extern int unk_380973C;

extern int fn_02381050(int *a1);
extern int fn_0238155C(int *a1, int *a2, int a3);
extern int fn_02381600(int *, int, int);
extern void fn_02382EF8(int *);
extern int fn_02383024(int a1, int a2, int a3);
extern void fn_023830C8(int, void *);
extern void fn_02383210(unsigned int);
extern void fn_02381698(int *, int *, int);
extern void fn_02381110(int *, void *, int, int *, int, int);
extern void fn_02380FAC(int *);
extern int fn_0238245C(void);
extern void fn_0238246C(void);
extern void fn_0238244C(int *);
extern unsigned long long fn_02381EB0(void);
extern int fn_0238222C(int *, unsigned long long, unsigned long long, void *, void *);
extern int fn_02380FE0(int *);

void fn_02389EAC(void);
int fn_02389F1C(void);
void fn_02389F30(void);
#pragma opt_loop_invariants off
#pragma opt_propagation off
void fn_0238A02C(void);
int fn_0238A4E0(int a1, int a2);
void fn_0238A50C(int a1, int a2, int a3);
int fn_0238A648(int a1);
int fn_0238A77C(int a1, int a2, void *a3, int a4);
int *fn_0238A7E0(int *result);
int *fn_0238A8F8(int *p);
int fn_0238AA20(void *a1);
int fn_0238AA4C(void *a1);
int fn_0238AA78(void *a1);
int fn_0238AAA4(void *a1);
int fn_0238AAD0(void *a1);
int fn_0238AAFC(void *a1);
int fn_0238AB28(void *a1);
int fn_0238AB54(void *a1);
int fn_0238AB80(void *a1);
int fn_0238ABCC(void *a1);
int fn_0238AC18(void *a1);
int fn_0238AC68(void *a1);
int fn_0238ACB8(void *a1);
int fn_0238AD0C(void *a1);
int fn_0238AD60(void *arg);
int fn_0238AD8C(void *arg);
int fn_0238ADB8(void *arg);
int fn_0238ADE4(void *arg);
int fn_0238AE10(void *arg);
int fn_0238AE3C(void *arg);
void fn_0238AE68(int format);
int fn_0238AF68(void);
void fn_0238AFA8(void);
int fn_0238AFE8(int a1);
int fn_0238B01C(int a1, int a2);
int fn_0238B08C(const void *a1, int a2);
int fn_0238B11C(void *a1, int a2);

/* 0x0238A648 */
int fn_0238A648(int a1) {
    word_380951C = 1;
    unk_3809520[103] = 1;
    fn_02389EAC();
    unk_3809520[103] = 0;
    fn_02382EF8(unk_3809520);
    fn_023830C8(5, (void *)fn_0238A50C);
    fn_02381698(unk_3809520, &unk_3809534, 4);
    fn_02381110(&unk_3809544, (void *)fn_0238A02C, 0, &dword_38096BC, 0x100, a1);
    fn_02380FAC(&unk_3809544);
    unk_3809720[14] = 0;
    fn_02381110(&unk_38096C4, (void *)fn_02389F30, 0, &unk_3809840, 0x100, a1 - 1);
    fn_02380FAC(&unk_38096C4);
    if (fn_0238245C() == 0)
        fn_0238246C();
    fn_0238244C(&unk_3809840);
    return fn_0238222C(&unk_3809840, fn_02381EB0(), 0x1388, (void *)fn_02389F1C, 0);
}

/* 0x0238A50C */
void fn_0238A50C(int a1, int a2, int a3) {
    if (a3 == 0) {
        unsigned int v4 = ((unsigned int)(a2 & 0x7F00) << 8) >> 16;
        switch (v4) {
        case 0:
        case 1:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 40:
        case 41:
            {
                int *p = unk_3809520;
                if (p[103] != 0) {
                    fn_0238A4E0((int)v4, 3);
                } else {
                    p[103] = 1;
                    unk_3809620[80] = (unsigned short)v4;
                    if (fn_02381600(p, 0, 0) == 0)
                        fn_0238A4E0((int)v4, 4);
                }
            }
            break;
        default:
            fn_0238A4E0((int)v4, 1);
            break;
        }
    }
}

/* 0x0238A4E0 */
int fn_0238A4E0(int a1, int a2) {
    return fn_02383024(5, ((a1 << 8) & 0x7F00) | 0x8000 | (a2 & 0xFF), 0);
}

/* 0x0238A02C */
#pragma opt_loop_invariants off
#pragma opt_propagation off
void fn_0238A02C(void) {
    int *v2;
    int one;
    int zero;
    unsigned short *v0;
    char *vB;
    v0 = (unsigned short *)0x027FFDE8;
    vB = (char *)v0 + 4;
    zero = 0;
    v2 = unk_3809520;
    one = 1;
    int c16 = 0x10;
    int c17 = 0x11;
    int c18 = 0x12;
    int c19 = 0x13;
    int two = 2;
    int c20 = 0x14;
    int c21 = 0x15;
    int c22 = 0x16;
    int c23 = 0x17;
    int c24 = 0x18;
    int c25 = 0x19;
    int c32 = 0x20;
    int c33 = 0x21;
    int c34 = 0x22;
    int c35 = 0x23;
    int c36 = 0x24;
    int c37 = 0x25;
    int c38 = 0x26;
    int c39 = 0x27;
    int c40 = 0x28;
    int c41 = 0x29;
    int x19;
    for (;;) {
        unsigned short cmd;
        fn_0238155C(v2, &x19, one);
        cmd = unk_3809620[0x50];
        switch (cmd) {
        case 0:
            fn_0238AF68();
            v2[103] = zero;
            fn_0238A4E0(zero, zero);
            break;
        case 1:
            fn_0238AE68(((unsigned)*v0 << 30) >> 31);
            v2[103] = zero;
            fn_0238A4E0(one, zero);
            break;
        case 16:
            fn_0238AE3C((void *)v0);
            v2[103] = zero;
            fn_0238A4E0(c16, zero);
            break;
        case 17:
            fn_0238ADE4((void *)v0);
            v2[103] = zero;
            fn_0238A4E0(c17, zero);
            break;
        case 18:
            fn_0238AD8C((void *)(v0 + 2));
            v2[103] = zero;
            fn_0238A4E0(c18, zero);
            break;
        case 19:
            if (fn_0238AD0C((void *)vB) == 0) {
                v2[103] = zero;
                fn_0238A4E0(c19, two);
            } else {
                v2[103] = zero;
                fn_0238A4E0(c19, zero);
            }
            break;
        case 20:
            if (fn_0238AC68((void *)vB) == 0) {
                v2[103] = zero;
                fn_0238A4E0(c20, two);
            } else {
                v2[103] = zero;
                fn_0238A4E0(c20, zero);
            }
            break;
        case 21:
            if (fn_0238ABCC((void *)vB) == 0) {
                v2[103] = zero;
                fn_0238A4E0(c21, two);
            } else {
                v2[103] = zero;
                fn_0238A4E0(c21, zero);
            }
            break;
        case 22:
            fn_0238AB54((void *)v0);
            v2[103] = zero;
            fn_0238A4E0(c22, zero);
            break;
        case 23:
            fn_0238AAFC((void *)(v0 + 1));
            v2[103] = zero;
            fn_0238A4E0(c23, zero);
            break;
        case 24:
            fn_0238AAA4((void *)(v0 + 2));
            v2[103] = zero;
            fn_0238A4E0(c24, zero);
            break;
        case 25:
            fn_0238AA4C((void *)(v0 + 2));
            v2[103] = zero;
            fn_0238A4E0(c25, zero);
            break;
        case 32:
            fn_0238AE10((void *)v0);
            v2[103] = zero;
            fn_0238A4E0(c32, zero);
            break;
        case 33:
            fn_0238ADB8((void *)v0);
            v2[103] = zero;
            fn_0238A4E0(c33, zero);
            break;
        case 34:
            fn_0238AD60((void *)(v0 + 2));
            v2[103] = zero;
            fn_0238A4E0(c34, zero);
            break;
        case 35:
            if (fn_0238ACB8((void *)vB) == 0) {
                v2[103] = zero;
                fn_0238A4E0(c35, two);
            } else {
                v2[103] = zero;
                fn_0238A4E0(c35, zero);
            }
            break;
        case 36:
            if (fn_0238AC18((void *)vB) == 0) {
                v2[103] = zero;
                fn_0238A4E0(c36, two);
            } else {
                v2[103] = zero;
                fn_0238A4E0(c36, zero);
            }
            break;
        case 37:
            if (fn_0238AB80((void *)vB) == 0) {
                v2[103] = zero;
                fn_0238A4E0(c37, two);
            } else {
                v2[103] = zero;
                fn_0238A4E0(c37, zero);
            }
            break;
        case 38:
            fn_0238AB28((void *)v0);
            v2[103] = zero;
            fn_0238A4E0(c38, zero);
            break;
        case 39:
            fn_0238AAD0((void *)(v0 + 1));
            v2[103] = zero;
            fn_0238A4E0(c39, zero);
            break;
        case 40:
            fn_0238AA78((void *)(v0 + 2));
            v2[103] = zero;
            fn_0238A4E0(c40, zero);
            break;
        case 41:
            fn_0238AA20((void *)(v0 + 2));
            v2[103] = zero;
            fn_0238A4E0(c41, zero);
            break;
        default:
            v2[103] = zero;
            fn_0238A4E0(cmd, one);
            break;
        }
    }
}

#pragma opt_loop_invariants reset
#pragma opt_propagation reset

/* 0x02389F30 */
void fn_02389F30(void) {
    RtcStatus1 status1;
    RtcStatus1 prevStatus1;
    RtcStatus2 status2;
    u32 flags;

    prevStatus1.alarm1Flag = 0;
    prevStatus1.alarm2Flag = 0;

    for (;;) {
        do {
            fn_02381050(&unk_380973C);
        } while (((int *)unk_3809520)[103] != 0);

        fn_0238AB54(&status1);
        if ((status1.alarm1Flag - prevStatus1.alarm1Flag == 1) ||
            (status1.alarm2Flag - prevStatus1.alarm2Flag == 1)) {
            fn_0238AAFC(&status2);
            flags = 0;
            if (status1.alarm1Flag) {
                flags |= 1;
                status2.alarm1Mode = 0;
            }
            if (status1.alarm2Flag) {
                flags |= 2;
                status2.alarm2Enable = 0;
            }
            fn_0238AAD0(&status2);
            fn_0238A4E0(0x30, flags);
        }
        prevStatus1 = status1;
    }
}

/* 0x02389F1C */
int fn_02389F1C(void) {
    return fn_02380FE0(&unk_380973C);
}

/* 0x02389EAC */
void fn_02389EAC(void) {
    RtcStatusWord v1;
    RtcStatusWord v2;
    fn_0238AB54(&v1);
    fn_0238AAFC(&v2);
    if (v1.b.b7 != 0 || v1.b.b6 != 0 || v2.b.b7 != 0) {
        v1.h = (v1.h & ~1u) | 1u;
        fn_0238AB28(&v1);
    }
    fn_0238AE68(1);
}
