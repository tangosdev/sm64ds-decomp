/* EXI general-purpose port control (ARM7). */

int fn_0238322C(int a1, int a2);
int fn_02383210(int a1);

int fn_0238322C(int a1, int a2) {
    int r = a2 | (~a1 & *(unsigned short *)0x4000134);
    *(unsigned short *)0x4000134 = (unsigned short)r;
    return r;
}

int fn_02383210(int a1) {
    return fn_0238322C(0xC000, (unsigned short)a1);
}
