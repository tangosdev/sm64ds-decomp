/* OS reset (ARM7). */

extern unsigned short word_3806FF8;
extern unsigned short word_3806FFC;

extern int fn_02383024(int a1, int a2, int a3);
extern int fn_023830C8(int a1, int a2);
extern void fn_02382B38(void);

int fn_02382BC8(void);
int fn_02382BB8(void);
void fn_02382B7C(int a1, int a2);
int fn_02382B4C(int a1);

/* 0x02382BC8 */
int fn_02382BC8(void) {
    int result = (int)&word_3806FF8;
    if (word_3806FF8 == 0) {
        word_3806FF8 = 1;
        return fn_023830C8(12, (int)&fn_02382B7C);
    }
    return result;
}

/* 0x02382BB8 */
int fn_02382BB8(void) {
    return word_3806FFC;
}

/* 0x02382B7C */
void fn_02382B7C(int a1, int a2) {
    if ((((unsigned int)a2 & 0x7F00) << 8 >> 16) == 16) {
        word_3806FFC = 1;
        return;
    }
    fn_02382B38();
}

/* 0x02382B4C */
int fn_02382B4C(int a1) {
    int v = a1 << 8;
    int r;
    do {
        r = fn_02383024(12, v, 0);
    } while (r != 0);
    return r;
}
