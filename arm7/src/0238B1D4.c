typedef unsigned int u32;
typedef unsigned short u16;

typedef struct MicWork {
    u32 unk00[8];
    u32 state;
    u16 control;
    u16 flags;
    u16 *buffer;
    u32 offset;
    u32 size;
    u32 unk34;
    u16 sample12;
    u16 sample8;
} MicWork;

extern MicWork word_380986C;

extern int fn_02388288(void);
extern int fn_02382AC4(void);
extern void fn_02382AD8(int irq);
extern int fn_023883E0(int module);
extern void fn_023883C8(int module);
extern void fn_02388384(int module);
extern void fn_023883FC(int command, int result);
extern int fn_023882B0(int module, int command, int argc, ...);
extern u16 fn_0238B900(void);
extern u16 fn_0238BA10(void);

void fn_0238B1D4(void) {
    if (!fn_02388288()) {
        int irq = fn_02382AC4();
        if (!fn_023883E0(2)) {
            fn_02382AD8(irq);
        } else {
            fn_023883C8(2);
            fn_02382AD8(irq);
            if ((word_380986C.flags & 1) == 1) {
                word_380986C.sample12 = fn_0238B900();
                if (word_380986C.flags & 2) {
                    word_380986C.sample12 ^= 0x8000;
                }
            } else {
                word_380986C.sample8 = fn_0238BA10();
                if (word_380986C.flags & 2) {
                    word_380986C.sample8 ^= 0x80;
                }
            }
            fn_02388384(2);
        }
    }

    if ((word_380986C.flags & 1) == 1) {
        *(u16 *)((char *)word_380986C.buffer + (word_380986C.offset & ~1)) = word_380986C.sample12;
        word_380986C.offset += 2;
        *(volatile u16 *)0x027fff94 = word_380986C.sample12;
        *(volatile u32 *)0x027fff90 = (u32)word_380986C.buffer + word_380986C.offset;
    } else {
        if ((word_380986C.offset & 1) == 0) {
            word_380986C.sample12 = word_380986C.sample8 & 0xff;
        } else {
            word_380986C.sample12 |= (word_380986C.sample8 << 8) & 0xff00;
            *(u16 *)((char *)word_380986C.buffer + (word_380986C.offset & ~1)) = word_380986C.sample12;
            *(volatile u16 *)0x027fff94 = word_380986C.sample12;
            *(volatile u32 *)0x027fff90 = (u32)word_380986C.buffer + word_380986C.offset;
        }
        word_380986C.offset++;
    }

    if (word_380986C.offset >= word_380986C.size) {
        word_380986C.offset = 0;
        if ((word_380986C.control & 0x10) == 0x10) {
            fn_023883FC(0x51, 0);
        } else if (!fn_023882B0(2, 0x42, 0)) {
            fn_023883FC(0x51, 4);
        } else {
            word_380986C.state = 4;
            *(volatile u16 *)0x0400010e &= ~0x80;
        }
    }

    *(volatile u32 *)0x0380fff8 |= 0x40;
}
