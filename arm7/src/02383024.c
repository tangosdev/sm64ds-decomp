typedef unsigned int u32;
typedef unsigned short u16;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

typedef union PXIFifoMessage {
    u32 raw;
    struct {
        u32 tag: 5;
        u32 err: 1;
        u32 data: 26;
    } e;
} PXIFifoMessage;

extern int fn_02382AC4(void);
extern int fn_02382AD8(int);

static inline int PXIi_SetToFifo(u32 data) {
    int enabled;

    if (*(vu16 *)0x4000184 & 0x4000) {
        *(vu16 *)0x4000184 |= 0xC000;
        return -1;
    }
    enabled = fn_02382AC4();
    if (*(vu16 *)0x4000184 & 2) {
        fn_02382AD8(enabled);
        return -2;
    }
    *(vu32 *)0x4000188 = data;
    fn_02382AD8(enabled);
    return 0;
}

int fn_02383024(int fifotag, u32 data, int err) {
    PXIFifoMessage fifomsg;

    fifomsg.e.tag = fifotag;
    fifomsg.e.err = err;
    fifomsg.e.data = data;
    return PXIi_SetToFifo(fifomsg.raw);
}
