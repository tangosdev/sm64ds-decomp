extern int dword_3806E5C;
struct ThreadInfoInit { int pad[5]; int slots[16]; };
extern int word_3806E60[];
extern int dword_3806E58;
extern int unk_3806F2C[];
extern int SDK_SYS_STACKSIZE;
extern int SDK_IRQ_STACKSIZE;
extern void sub_37F8000(void);
extern int fn_023A0370(int);

void fn_02381210(void) {
    int i;
    int stackLo;
    int sysSize;
    int irqEnd;

    if (dword_3806E5C != 0)
        return;
    dword_3806E5C = 1;

    for (i = 0; i < 16; i++)
        ((struct ThreadInfoInit *)word_3806E60)->slots[i] = 0;

    dword_3806E58 = (int)&word_3806E60[2];

    unk_3806F2C[0x15] = 0x10;
    unk_3806F2C[0x14] = 0;
    unk_3806F2C[0x12] = 1;
    unk_3806F2C[0x13] = 0;
    unk_3806F2C[0x16] = 0;
    word_3806E60[5] = (int)unk_3806F2C;
    word_3806E60[3] = (int)unk_3806F2C;
    word_3806E60[2] = (int)unk_3806F2C;

    sysSize = (int)&SDK_SYS_STACKSIZE;
    if (sysSize == 0)
        stackLo = (int)sub_37F8000 - sysSize;
    else
        stackLo = (0x0380FF80 - (int)&SDK_IRQ_STACKSIZE) - sysSize;

    irqEnd = 0x0380FF80 - (int)&SDK_IRQ_STACKSIZE;
    unk_3806F2C[0x1B] = irqEnd;
    unk_3806F2C[0x1A] = stackLo;
    unk_3806F2C[0x1C] = 0;
    *(unsigned int *)(irqEnd - 4) = 0xD73BFDF7u;
    *(unsigned int *)unk_3806F2C[0x1A] = 0xFBDD37BBu;
    *(unsigned short *)((char *)unk_3806F2C + 0x74) = 0;

    *(unsigned short *)((char *)word_3806E60 + 2) = 0x10;
    *(unsigned short *)((char *)word_3806E60 + 0) = 0;
    *(unsigned short *)((char *)word_3806E60 + 4) = 0;
    *(int *)0x027FFFA4 = (int)word_3806E60;
    fn_023A0370(0);
}
