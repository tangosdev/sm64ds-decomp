extern unsigned char unk_38070B8[];
extern int dword_38070B4;
extern int fn_02383450(int volume, int pan);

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
