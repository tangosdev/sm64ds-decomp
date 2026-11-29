/* OS interrupt table and IE mask primitives (ARM7). */

extern char unk_3806E14[];
extern char unk_3806E18[];
extern char unk_3806E1C[];
extern int jpt_37F8484[];
extern char off_3806E44[];
extern char unk_3806DE4[];
extern short word_3806DE0;
extern int dword_27FFC3C;

int *fn_02380A20(void);
unsigned int fn_02380978(unsigned int a1, int a2);
void *fn_0238092C(int a1, int a2, int a3);
int fn_023808F8(int a1);
int fn_023808C0(int a1);
int fn_02380884(int a1);

/* 0x02380A20 */
int *fn_02380A20(void) {
    word_3806DE0 = 0;
    dword_27FFC3C = 0;
    return &dword_27FFC3C;
}

/* 0x02380978 */
unsigned int fn_02380978(unsigned int a1, int a2) {
    int v2 = 0;
    char *v6 = 0;
    do {
        if (a1 & 1) {
            v6 = 0;
            if (v2 >= 8 && v2 <= 11) {
                v6 = &unk_3806DE4[12 * (v2 - 8)];
            } else if (v2 >= 3 && v2 <= 6) {
                v6 = &unk_3806DE4[12 * (v2 + 1)];
            } else if (v2 == 0) {
                v6 = off_3806E44;
            } else {
                jpt_37F8484[v2] = a2;
            }
            if (v6 != 0) {
                *(int *)v6 = a2;
                ((int *)v6)[2] = 0;
                ((int *)v6)[1] = 1;
            }
        }
        a1 >>= 1;
        ++v2;
    } while (v2 < 25);
    return a1;
}

/* 0x0238092C */
void *fn_0238092C(int a1, int a2, int a3) {
    int v3 = 12 * a1;
    *(int *)(unk_3806E14 + v3) = a2;
    *(int *)(unk_3806E1C + v3) = a3;
    fn_023808C0(1 << (a1 + 3));
    *(int *)(unk_3806E18 + v3) = 1;
    return unk_3806E18;
}

/* 0x023808F8 */
int fn_023808F8(int a1) {
    volatile unsigned short *r1 = (volatile unsigned short *)0x4000208;
    volatile unsigned int *r2 = (volatile unsigned int *)0x4000210;
    unsigned short save = *r1;
    int v;
    *r1 = 0;
    v = *r2;
    *r2 = a1;
    (void)*r1;
    *r1 = save;
    return v;
}

/* 0x023808C0 */
int fn_023808C0(int a1) {
    volatile unsigned int *r2 = (volatile unsigned int *)0x4000210;
    volatile unsigned short *r1 = (volatile unsigned short *)0x4000208;
    unsigned short save = *r1;
    int v;
    *r1 = 0;
    v = *r2;
    *r2 = v | a1;
    (void)*r1;
    *r1 = save;
    return v;
}

/* 0x02380884 */
int fn_02380884(int a1) {
    volatile unsigned int *r2 = (volatile unsigned int *)0x4000210;
    volatile unsigned short *r1 = (volatile unsigned short *)0x4000208;
    unsigned short save = *r1;
    int v;
    *r1 = 0;
    v = *r2;
    *r2 = v & ~a1;
    (void)*r1;
    *r1 = save;
    return v;
}
