/* ARM7 file-system initialization hooks. */

extern int dword_3808778;
extern int dword_380877C;
extern int dword_3808780;
extern int dword_3808784[];
extern int dword_380878C[];
extern int fn_02380A4C(void);
extern int *fn_02397CC8(void);
extern void fn_0239721C(int);

int *fn_023871C4(int *value) {
    dword_380877C = (int)value;
    dword_3808780 = fn_02380A4C();
    dword_3808784[0] = 0;
    dword_3808784[1] = 0;
    dword_380878C[0] = 0;
    dword_380878C[1] = 0;
    return fn_02397CC8();
}

void fn_023871B8(int arg) {
    fn_0239721C(arg);
}

int *fn_02387184(int *result) {
    if (dword_3808778 == 0) {
        dword_3808778 = 1;
        result = fn_023871C4(result);
    }
    return result;
}
