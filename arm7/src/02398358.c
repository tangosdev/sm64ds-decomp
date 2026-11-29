typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

#define WL_REG(offset) (*(vu16 *)((u32)(offset) + 0x04800000U + 0x8000U))
#define wlWorkPlain (*(WlWork **)0x0380FFF4)

typedef struct WlTestReg {
    u16 offset;
    u16 mask;
} WlTestReg;

extern unsigned char dat_27D6734[];
extern unsigned char unk_27D680C[];

#define test_pattern ((const u16 *)(dat_27D6734 - 8))
#define test_reg ((const WlTestReg *)(unk_27D680C - 0x6C))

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
