/* OS tick counter (ARM7). */

extern unsigned short word_3806FD0;
extern int dword_3806FD4;
extern int dword_3806FD8[2];
extern unsigned long long qword_3806FD8;

extern void fn_02381E94(int);
extern int fn_0238092C(int a1, int a2, int a3);
extern void fn_02380378(int, void *);
extern void fn_023802C0(int);
extern int fn_02382AC4(void);
extern int fn_02382AD8(int);

short *fn_02381FF8(void);
int fn_02381FE8(void);
int fn_02381F60(void);
long long fn_02381EB0(void);

/* 0x02381FF8 */
short *fn_02381FF8(void) {
    short *result = (short *)&word_3806FD0;
    if (word_3806FD0 == 0) {
        word_3806FD0 = 1;
        fn_02381E94(0);
        dword_3806FD8[0] = 0;
        dword_3806FD8[1] = 0;
        *(volatile unsigned short *)0x04000102 = 0;
        *(volatile unsigned short *)0x04000100 = 0;
        *(volatile unsigned short *)0x04000102 = 0xC1;
        fn_02380378(8, (void *)fn_02381F60);
        fn_023802C0(8);
        dword_3806FD4 = 0;
        result = (short *)&dword_3806FD4;
    }
    return result;
}

/* 0x02381FE8 */
int fn_02381FE8(void) {
    return word_3806FD0;
}

/* 0x02381F60 */
int fn_02381F60(void) {
    ++qword_3806FD8;
    if (dword_3806FD4 != 0) {
        *(volatile unsigned short *)0x4000102 = 0;
        *(volatile unsigned short *)0x4000100 = 0;
        *(volatile unsigned short *)0x4000102 = 0xC1;
        dword_3806FD4 = 0;
    }
    return fn_0238092C(0, (int)fn_02381F60, 0);
}

/* 0x02381EB0 */
long long fn_02381EB0(void) {
    int v0 = fn_02382AC4();
    volatile unsigned short v2 = *(volatile unsigned short *)0x4000100;
    volatile unsigned long long v3 = qword_3806FD8 & 0xFFFFFFFFFFFFULL;
    if ((*(volatile int *)0x4000214 & 8) != 0 && (v2 & 0x8000) == 0)
        ++v3;
    fn_02382AD8(v0);
    return (v3 << 16) | v2;
}
