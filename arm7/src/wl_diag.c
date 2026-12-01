/* Diag.c -- MAC register/memory and baseband self tests of the wireless driver.
 * Production consolidation (same bytes,
 * genuine C). Exported symbols keep the enrolled fn_ storage names because other
 * ARM7 sources extern them for cross-TU linking; the recovered names (Marionea
 * Diag.c: DiagBaseBand/DiagMacMemory/DiagMacRegister) are given in the comments.
 *
 * Member order is the original source order; mwccarm emits the object text in
 * reverse, so the bytes land ascending as enrolled. */


/* ---- member 0x02398358 ---- */
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

#define WL_REG(offset) (*(vu16 *)((u32)(offset) + 0x04800000U + 0x8000U))
#define wlWorkPlain (*(WlWork **)0x0380FFF4)

typedef struct WlTestReg {
    u16 offset;
    u16 mask;
} WlTestReg;

static const u16 test_pattern[3] = { 0xFFFF, 0x5A5A, 0xA5A5 };

static const u16 BBPDiagSkipAdrsES1[25] = {
    0x0002, 0x0004, 0x0005, 0x0006, 0x0007, 0x001C, 0x001D, 0x001E,
    0x001F, 0x0020, 0x0021, 0x0026, 0x0029, 0x002C, 0x002D, 0x002E,
    0x002F, 0x0030, 0x0033, 0x0034, 0x0035, 0x0036, 0x0037, 0x0065,
    0x0000
};

static const u16 BBPDiagSkipAdrsRelease[28] = {
    0x0000, 0x0009, 0x000A, 0x000B, 0x000C, 0x000D, 0x000E, 0x000F,
    0x0010, 0x0011, 0x0012, 0x0014, 0x0015, 0x0016, 0x0017, 0x0018,
    0x0019, 0x001A, 0x0027, 0x004D, 0x005D, 0x005E, 0x005F, 0x0060,
    0x0061, 0x0064, 0x0066, 0x0000
};

static const WlTestReg test_reg[27] = {
    { 0x0006, 0x003F }, { 0x0018, 0xFFFF }, { 0x001A, 0xFFFF },
    { 0x001C, 0xFFFF }, { 0x0020, 0xFFFF }, { 0x0022, 0xFFFF },
    { 0x0024, 0xFFFF }, { 0x002A, 0x07FF }, { 0x0050, 0xFFFF },
    { 0x0052, 0xFFFF }, { 0x0056, 0x0FFE }, { 0x0058, 0x1FFE },
    { 0x005A, 0x0FFE }, { 0x005C, 0x0FFF }, { 0x0062, 0x1FFE },
    { 0x0064, 0x0FFF }, { 0x0068, 0x1FFE }, { 0x006C, 0x0FFF },
    { 0x0074, 0x1FFE }, { 0x0122, 0xFFFF }, { 0x0124, 0xFFFF },
    { 0x0128, 0xFFFF }, { 0x0130, 0x0FFF }, { 0x0132, 0x8FFF },
    { 0x0134, 0xFFFF }, { 0x0140, 0xFFFF }, { 0x0142, 0xFFFF }
};

typedef struct WlWork {
    unsigned char padding[0x302];
    u16 errors;
} WlWork;

void fn_02398358(void) {
    u32 j, errors, i;
    errors = 0;
    i = 0;
    for (; i < 3; i++) {
        for (j = 0; j < 27; j++) {
            vu16 *reg = &WL_REG(test_reg[j].offset);
            u32 value = test_pattern[i] & test_reg[j].mask;
            *reg = value;
            if (*reg != value) {
                if (errors++ > 32) {
                    goto end;
                }
            }
        }
    }
    {
        u16 pattern;
        u32 k;
        k = 0;
        pattern = 0x1234;
        for (; k < 27; k++) {
            WL_REG(test_reg[k].offset) = pattern & test_reg[k].mask;
            pattern += 0x1234;
        }
    }
    {
        u32 k;
        u16 pattern;
        k = 0;
        pattern = 0x1234;
        for (; k < 27; k++) {
            if (WL_REG(test_reg[k].offset) != (pattern & test_reg[k].mask)) {
                if (errors++ > 32) {
                    goto end;
                }
            }
            pattern += 0x1234;
        }
    }
    {
        u32 k;
        for (k = 0; k < 27; k++) {
            vu16 *reg = &WL_REG(test_reg[k].offset);
            *reg = 0;
            if (*reg != 0) {
                if (errors++ > 32) {
                    goto end;
                }
            }
        }
    }
end:
    if (errors) {
        wlWorkPlain->errors |= 1;
    }
}

/* ---- member 0x023981D0 ---- */
/* storage 0x023981D0 runtime 0x027CA148 linked 0x188 main ARM.
 * RAM test over the halfword block at 0x4804000: countdown fill, two
 * alternating fills, each verified after writing; past 0x20 errors bail
 * to the flag writeback (bit 1 ORed at [*(0x380FFF4)+0x302]). */
unsigned int fn_023981D0(void) {
    unsigned int result = 0;
    {
        unsigned int i;
        unsigned short *p = (unsigned short *)0x4804000;
        unsigned short v = 0xFFFF;
        unsigned short t;
        for (i = 0; i < 0x2000; i += 2) {
            t = v--;
            *p++ = t;
        }
    }
    {
        unsigned short *p = (unsigned short *)0x4804000;
        unsigned short e = 0xFFFF;
        unsigned int j = 0;
        while (j < 0x2000) {
            if (*p != e) {
                if (result++ > 0x20)
                    goto fail;
            }
            j += 2;
            p++;
            e--;
        }
    }
    {
        unsigned short *p = (unsigned short *)0x4804000;
        unsigned short v = 0x5A5A;
        unsigned int i = 0;
        while (i < 0x2000) {
            *p++ = v;
            i += 2;
            v = ~v;
        }
    }
    {
        unsigned short *p = (unsigned short *)0x4804000;
        unsigned short e = 0x5A5A;
        unsigned int j = 0;
        while (j < 0x2000) {
            if (*p != e) {
                if (result++ > 0x20)
                    goto fail;
            }
            j += 2;
            p++;
            e = ~e;
        }
    }
    {
        unsigned short *p = (unsigned short *)0x4804000;
        unsigned short v = 0xA5A5;
        unsigned int i = 0;
        while (i < 0x2000) {
            *p++ = v;
            i += 2;
            v = ~v;
        }
    }
    {
        unsigned short *p = (unsigned short *)0x4804000;
        unsigned short e = 0xA5A5;
        unsigned int j = 0;
        while (j < 0x2000) {
            if (*p != e) {
                if (result++ > 0x20)
                    goto fail;
            }
            j += 2;
            p++;
            e = ~e;
        }
    }
fail:
    if (result != 0) {
        unsigned char *base = *(unsigned char **)0x380FFF4;
        unsigned short *reg = (unsigned short *)(base + 0x302);
        result = *reg | 2;
        *reg = (unsigned short)result;
    }
    return result;
}

/* ---- member 0x02397ED4 ---- */
/* storage 0x02397ED4 runtime 0x027C9E4C linked 0x2FC main ARM.
 * Eight 0x69 self-test loops over two halfword index tables sharing one
 * fail label; a nonzero fail count sets bit 3 at base+0x302. Returns
 * nothing: R0 on exit is whatever the last loop left there. */

extern int fn_02395BE0(int a1, int a2); /* =0x027C7B58 */
extern int fn_02395C74(int a1); /* =0x027C7BEC */

void fn_02397ED4(void) {
    unsigned int v0;
    const unsigned short *v1;

    v0 = 0;
    if (*(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x5B0) == 5)
        v1 = BBPDiagSkipAdrsES1;
    else
        v1 = BBPDiagSkipAdrsRelease;
    {
        unsigned int i;
        int vv;
        int minus1;
        int result;
        i = 0;
        vv = 255;
        minus1 = -1;
        while (i < 0x69) {
            result = fn_02395BE0(i, vv);
            if (result == minus1) {
                v0 = 1;
                goto fail;
            }
            i++;
        }
    }
    {
        unsigned int idx;
        unsigned int outer;
        int t;
        outer = 0;
        idx = outer;
        while (outer < 0x69) {
            if (outer == v1[idx])
                idx++;
            else {
                t = fn_02395C74(outer);
                t = (unsigned short)t;
                if (t != 255) {
                    if (v0++ > 0x20)
                        goto fail;
                }
            }
            outer++;
        }
    }
    {
        unsigned int j;
        int zero;
        j = 0;
        zero = j;
        while (j < 0x69) {
            fn_02395BE0(j, zero);
            j++;
        }
    }
    {
        unsigned int outer;
        unsigned int idx;
        int t;
        outer = 0;
        idx = outer;
        while (outer < 0x69) {
            if (outer == v1[idx])
                idx++;
            else {
                t = fn_02395C74(outer);
                t = (unsigned short)t;
                if (t != 0) {
                    if (v0++ > 0x20)
                        goto fail;
                }
            }
            outer++;
        }
    }
    {
        unsigned short v10;
        unsigned int k;
        v10 = 0x55;
        k = 0;
        while (k < 0x69) {
            fn_02395BE0(k, v10);
            k++;
            v10 = ~v10;
        }
    }
    {
        unsigned int outer;
        unsigned short v12;
        unsigned int idx;
        int t;
        v12 = 0x55;
        outer = 0;
        idx = outer;
        while (outer < 0x69) {
            if (outer == v1[idx])
                idx++;
            else {
                t = fn_02395C74(outer);
                t = (unsigned short)t;
                if (t != v12) {
                    if (v0++ > 0x20)
                        goto fail;
                }
            }
            outer++;
            t = ~v12;
            t &= 0xFF;
            v12 = t;
        }
    }
    {
        unsigned int m;
        unsigned short v15;
        int t;
        v15 = 0xFF;
        m = 0;
        while (m < 0x69) {
            fn_02395BE0(m, v15);
            m++;
            t = v15 - 1;
            v15 = t;
        }
    }
    {
        unsigned int outer;
        unsigned short v17;
        unsigned int idx;
        int t;
        v17 = 0xFF;
        outer = 0;
        idx = outer;
        while (outer < 0x69) {
            if (outer == v1[idx])
                idx++;
            else {
                t = fn_02395C74(outer);
                t = (unsigned short)t;
                if (t != v17) {
                    if (v0++ > 0x20)
                        goto fail;
                }
            }
            outer++;
            t = v17 - 1;
            v17 = t;
        }
    }
    {
        int zero;
        unsigned int n;
        unsigned short v22;
        unsigned int outer;
        unsigned int idx;
        int one;
        int t;
        outer = 0;
        idx = outer;
        one = 1;
        zero = outer;
        while (outer < 0x69) {
            if (outer == v1[idx])
                idx++;
            else {
                v22 = one;
                n = zero;
                while (n < 9) {
                    fn_02395BE0(outer, v22);
                    t = fn_02395C74(outer);
                    t = (unsigned short)t;
                    if (t != v22) {
                        if (v0++ > 0x20)
                            goto fail;
                    }
                    t = 2 * v22;
                    t &= 0xFF;
                    v22 = t;
                    n++;
                }
            }
            outer++;
        }
    }
fail:
    if (v0 != 0)
        *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x302) |= 8;
}
