/* Unenrolled grouped-TU smoke fixture for arm7/match_one.py --swap-file.
 * mwccarm emits one .text section per function in reverse source order.
 * fn_02380B30 is static so fn_02380B34 must use the same-object definition. */

extern int fn_02380B94(int, int, int, int);
extern int dword_27FFFE8;
static void fn_02380B30(void);

int fn_02380B34(int a1) {
    return ((int (*)(int, int, int, int))fn_02380B94)(
        a1, (int)&dword_27FFFE8, (int)fn_02380B30, 1);
}

static void fn_02380B30(void) {
}

void fn_02380B2C(void) {
}

int fn_02380B24(char *a1) {
    return *(unsigned short *)(a1 + 4);
}
