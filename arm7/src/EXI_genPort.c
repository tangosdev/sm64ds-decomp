/* EXI general-purpose port control (ARM7). */

int EXIi_SetBitRcnt0L(int a1, int a2);
int EXIi_SelectRcnt(int a1);

int EXIi_SetBitRcnt0L(int a1, int a2) {
    int r = a2 | (~a1 & *(unsigned short *)0x4000134);
    *(unsigned short *)0x4000134 = (unsigned short)r;
    return r;
}

int EXIi_SelectRcnt(int a1) {
    return EXIi_SetBitRcnt0L(0xC000, (unsigned short)a1);
}
