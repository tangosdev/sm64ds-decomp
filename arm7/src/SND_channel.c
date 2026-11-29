/* SND channel control (ARM7). */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern int dword_38070B4;
extern unsigned char unk_38070B8[];

#define reg_SNDoff(off)     ((char *)((off) + 0x4000000))
#define reg_SOUNDoffCNT(off) (*(volatile unsigned int *)(reg_SNDoff(off) + 0x400))
#define reg_SOUNDoffSAD(off) (*(volatile unsigned int *)(reg_SNDoff(off) + 0x404))
#define reg_SOUNDoffTMR(off) (*(volatile unsigned short *)(reg_SNDoff(off) + 0x408))
#define reg_SOUNDoffPNT(off) (*(volatile unsigned short *)(reg_SNDoff(off) + 0x40A))
#define reg_SOUNDoffLEN(off) (*(volatile unsigned int *)(reg_SNDoff(off) + 0x40C))

void fn_02383410(void);
int fn_02383770(int chnIdx, int data, int format, int loop, int loopStart,
                int loopLength, int volume, int volumeDiv, int timer, int pan);
void fn_023836E0(int channel, int duty, int volume, int volumeDiv, int timer, int pan);
int fn_02383658(int channel, int volume, int pan, int timer, int timer2);
int fn_02383634(int a1, int a2);
unsigned short *fn_023835B0(int a1, int a2, int a3);
unsigned short *fn_02383598(int a1, short a2);
void fn_0238353C(int a1, char a2);
int fn_02383520(int a1);
void fn_023834BC(int a1);
int fn_02383450(int result, int a2);
int fn_02383438(void);
int fn_02383420(void);

/* 0x02383410 */
asm void fn_02383410(void) {
    LDR IP, =0x4D47
    ADD IP, PC, IP
    BX IP
}

/* 0x02383770 */
int fn_02383770(int chnIdx, int data, int format, int loop, int loopStart,
                int loopLength, int volume, int volumeDiv, int timer, int pan) {
    unsigned int off = chnIdx * 0x10;
    unk_38070B8[chnIdx] = (signed char)volume;
    if (dword_38070B4 > 0 && ((1 << chnIdx) & 0xFFF5) != 0)
        volume = fn_02383450(volume, pan);
    reg_SOUNDoffCNT(off) =
        (format << 29) | (loop << 27) | (pan << 16) | (volumeDiv << 8) | volume;
    reg_SOUNDoffTMR(off) = (unsigned short)(0x10000 - timer);
    reg_SOUNDoffPNT(off) = (unsigned short)loopStart;
    reg_SOUNDoffLEN(off) = loopLength;
    reg_SOUNDoffSAD(off) = data;
    return loopLength;
}

/* 0x023836E0 */
void fn_023836E0(int channel, int duty, int volume, int volumeDiv, int timer, int pan) {
    unsigned int channelOffset = (unsigned int)channel << 4;

    unk_38070B8[channel] = (unsigned char)volume;
    if (dword_38070B4 > 0 && (0xFFF5u & (1u << channel)) != 0)
        volume = fn_02383450(volume, pan);
    {
        unsigned int control = ((unsigned int)duty << 24) | 0x60000000u |
                               ((unsigned int)pan << 16) | ((unsigned int)volumeDiv << 8);
        *(volatile unsigned int *)(0x04000400u + channelOffset) = (unsigned int)volume | control;
    }
    *(volatile unsigned short *)(0x04000408u + channelOffset) = 0x10000u - (unsigned int)timer;
}

/* 0x02383658 */
int fn_02383658(int channel, int volume, int pan, int timer, int timer2) {
    int base = channel << 4;
    int packed;
    char *io;
    unk_38070B8[channel] = (unsigned char)volume;
    if (dword_38070B4 > 0 && ((1 << channel) & 0xFFF5) != 0)
        volume = fn_02383450(volume, timer2);
    volume |= (timer2 << 16) | 0x60000000 | (pan << 8);
    packed = volume;
    io = (char *)(base + 0x04000000);
    *(int *)(io + 0x400) = packed;
    io += 0x400;
    *(unsigned short *)(io + 8) = (unsigned short)(0x10000 - timer);
    return (int)io;
}

/* 0x02383634 */
int fn_02383634(int a1, int a2) {
    int *v2 = (int *)(0x4000400 + 16 * a1);
    int v3 = *v2 & 0x7FFFFFFF;
    int result = a2 & 1;
    if (result)
        v3 |= 0x8000;
    *v2 = v3;
    return result;
}

/* 0x023835B0 */
unsigned short *fn_023835B0(int a1, int a2, int a3) {
    unsigned short *v2;
    unsigned char *p;
    unsigned char b;
    unk_38070B8[a1] = a2;
    if (dword_38070B4 > 0 && ((1 << a1) & 0xFFF5)) {
        p = (unsigned char *)((a1 << 4) + 0x4000000);
        b = ((volatile unsigned char *)p)[0x402];
        a2 = fn_02383450(a2, b);
    }
    a2 |= a3 << 8;
    v2 = (unsigned short *)((a1 << 4) + 0x4000000);
    v2[0x200] = a2;
    return v2 + 0x200;
}

/* 0x02383598 */
unsigned short *fn_02383598(int a1, short a2) {
    unsigned short *result;
    a2 = 0x10000 - a2;
    result = (unsigned short *)((a1 << 4) + 0x4000000);
    result[0x204] = a2;
    return result + 0x200;
}

/* 0x0238353C */
void fn_0238353C(int a1, char a2) {
    int v2 = a1 << 4;
    ((unsigned char *)(v2 + 0x4000000))[0x402] = a2;
    if (dword_38070B4 > 0 && ((1 << a1) & 0xFFF5))
        ((unsigned char *)(v2 + 0x4000000))[0x400] =
            fn_02383450(unk_38070B8[a1], a2);
}

/* 0x02383520 */
int fn_02383520(int a1) {
    unsigned char *p = (unsigned char *)((a1 << 4) + 0x4000000);
    return (p[0x403] & 0x80) != 0;
}

/* 0x023834BC */
void fn_023834BC(int a1) {
    int i;
    dword_38070B4 = a1;
    for (i = 0; i < 16; i++)
        if ((1 << i) & 0xFFF5) {
            int v = i << 4;
            unsigned char b = ((volatile unsigned char *)(v + 0x4000000))[0x402];
            ((unsigned char *)(v + 0x4000000))[0x400] =
                fn_02383450(unk_38070B8[i], b);
        }
}

/* 0x02383450 */
int fn_02383450(int result, int a2) {
    if (a2 < 24)
        return (result * (dword_38070B4 * (a2 + 40) + ((0x7FFF - dword_38070B4) << 6))) >> 21;
    if (a2 > 104)
        return (result * (-dword_38070B4 * (a2 - 40) + ((dword_38070B4 + 0x7FFF) << 6))) >> 21;
    return result;
}

/* 0x02383438 */
int fn_02383438(void) {
    unsigned char *p = (unsigned char *)0x4000501;
    int result = *p | 0x80;
    *p = result;
    return result;
}

/* 0x02383420 */
int fn_02383420(void) {
    unsigned char *p = (unsigned char *)0x4000501;
    int result = *p & ~0x80;
    *p = result;
    return result;
}

