/* SND shared-work access (ARM7). mwccarm emits the functions in reverse source order. */

extern int dword_38075C0;
extern int fn_02383520(int);
extern int fn_02383C90(int);

int fn_02386814(int a1, int a2, int a3) {
    int result = dword_38075C0 + 0x24 * a1 + (a2 << 1);
    *(unsigned short *)(result + 32) = (unsigned short)a3;
    return result;
}

int fn_023867F8(int a1, int a2) {
    int result = dword_38075C0 + (a1 << 1) + 0x200;
    *(unsigned short *)(result + 96) = (unsigned short)a2;
    return result;
}

#pragma opt_propagation off
int fn_02386758(void) {
    unsigned short channels = 0;
    unsigned short captures = channels;
    int result = dword_38075C0;
    int i;
    int one;
    if (result == 0)
        return result;
    i = 0;
    one = 1;
    do {
        if (fn_02383520(i))
            channels = (unsigned short)(channels | (one << i));
        ++i;
    } while (i < 16);
    if (fn_02383C90(0))
        captures = (unsigned short)(captures | 1);
    if (fn_02383C90(1))
        captures = (unsigned short)(captures | 2);
    *(unsigned short *)(dword_38075C0 + 8) = channels;
    result = dword_38075C0;
    *(unsigned short *)(result + 10) = captures;
    return result;
}
