/* ARM7 file-system initialization hooks. */

/* FS runtime state of the retail vintage (coined names; newer SDK reshaped these). */
static int FSi_IsInitialized;
static int FSi_CardState;
static int FSi_CurrentDir;
static int FSi_FileTable[2];
static int FSi_ArchiveState[5];
#define dword_3808778 FSi_IsInitialized
#define dword_380877C FSi_CardState
#define dword_3808780 FSi_CurrentDir
#define dword_3808784 FSi_FileTable
#define dword_380878C FSi_ArchiveState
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
