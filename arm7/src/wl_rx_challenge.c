/* Wireless authentication challenge-text helpers. Physically separated from
 * RxAuthFrame; original file membership uncertain. */
extern volatile unsigned short half_4808044;
extern char *unk_380FFF4;
extern void fn_023952E4(unsigned short value);
extern unsigned fn_02395334(void *bytes);
extern unsigned short fn_023952B0(void);

void SetChallengeText(int index, char *packet) {
    unsigned i;
    unsigned short mixed;
    unsigned count;
    unsigned short *dst;

    mixed = (unsigned short)(half_4808044 + (half_4808044 << 8));
    if (mixed == 0)
        mixed = 1;
    fn_023952E4(mixed);
    *(unsigned short *)(*(int *)(unk_380FFF4 + 0x2E0) + index * 0x1C + 0xE) = mixed;
    dst = (unsigned short *)(packet + 0x34);
    count = fn_02395334(packet + 0x33);
    for (i = 0; i < count; i += 2)
        *dst++ = fn_023952B0();
}

int CheckChallengeText(unsigned short *packet) {
    unsigned i;
    unsigned count;
    unsigned short *cursor;

    fn_023952E4(*(unsigned short *)(*(int *)(unk_380FFF4 + 0x2E0) + packet[1] * 0x1C + 0xE));
    cursor = (unsigned short *)((char *)packet + 0x34);
    count = fn_02395334((char *)packet + 0x33);
    for (i = 0; i < (count >> 1); i++) {
        if (*cursor++ != fn_023952B0())
            return 0;
    }
    if ((count & 1) != 0 && (unsigned char)*cursor != (unsigned char)fn_023952B0())
        return 0;
    return 1;
}

