/* PXI FIFO transport (ARM7). */
extern int fn_02382AC4(void);
extern int fn_02382AD8(int);
extern int unk_3807004[];
extern unsigned short word_3807000;
extern unsigned int fn_02380978(unsigned int, int);
extern int fn_023808C0(int);
extern int fn_02382B28(int);

typedef unsigned int u32;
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

typedef struct {
    unsigned int idx:5;
    unsigned int b5:1;
    unsigned int rest:26;
} irq_bits_t;

typedef union {
    unsigned int w;
    irq_bits_t b;
} irq_word_t;

typedef void (*irq_handler_t)(unsigned int, unsigned int, unsigned int);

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


int fn_0238313C(void);
int fn_023830C8(int a1, int a2);
int fn_02383024(int fifotag, u32 data, int err);

void fn_02382F04(void);

/* 0x0238313C */
int fn_0238313C(void) {
    int v0 = fn_02382AC4();
    if (word_3807000 == 0) {
        int v1;
        int *p;
        int v3;
        volatile unsigned short *v4;
        word_3807000 = 1;
        v1 = 0;
        p = (int *)0x27FFC00;
        p[227] = 0;
        do
            unk_3807004[v1++] = 0;
        while (v1 < 32);
        fn_02380978(0x40000, (int)&fn_02382F04);
        fn_023808C0(0x40000);
        *(volatile unsigned short *)0x4000184 = 0xC408;
        v3 = 8;
        v4 = (volatile unsigned short *)0x4000180;
        while (v3 >= 0) {
            *v4 = v3 << 8;
            fn_02382B28(0x3E8);
            if ((*v4 & 0xF) != v3)
                v3 = 8;
            --v3;
        }
    }
    return fn_02382AD8(v0);
}

/* 0x023830C8 */
int fn_023830C8(int a1, int a2) {
    int v = fn_02382AC4();
    int *p = (int *)0x27FFC00;
    unk_3807004[a1] = a2;
    if (a2 != 0)
        p[227] |= 1 << a1;
    else
        p[227] &= ~(1 << a1);
    return fn_02382AD8(v);
}

/* 0x02383024 */
int fn_02383024(int fifotag, u32 data, int err) {
    PXIFifoMessage fifomsg;

    fifomsg.e.tag = fifotag;
    fifomsg.e.err = err;
    fifomsg.e.data = data;
    return PXIi_SetToFifo(fifomsg.raw);
}

/* 0x02382F04 */
void fn_02382F04(void) {
    irq_word_t v;
    int v2;
    while (1) {
        if (*(volatile unsigned short *)0x4000184 & 0x4000) {
            *(volatile unsigned short *)0x4000184 |= 0xC000;
            v2 = -3;
        } else {
            int lk = fn_02382AC4();
            if (*(volatile unsigned short *)0x4000184 & 0x100) {
                fn_02382AD8(lk);
                v2 = -4;
            } else {
                v.w = *(volatile unsigned int *)0x4100000;
                fn_02382AD8(lk);
                v2 = 0;
            }
        }
        if (v2 == -4)
            break;
        if (v2 == -3)
            continue;
        if (v.b.idx == 0)
            continue;
        {
            irq_handler_t h = (irq_handler_t)unk_3807004[v.b.idx];
            if (h != 0) {
                h(v.b.idx, v.b.rest, v.b.b5);
                continue;
            }
        }
        if (v.b.b5 != 0)
            continue;
        v.w |= 0x20;
        if (*(volatile unsigned short *)0x4000184 & 0x4000) {
            *(volatile unsigned short *)0x4000184 |= 0xC000;
            continue;
        }
        {
            int lk = fn_02382AC4();
            if (*(volatile unsigned short *)0x4000184 & 2) {
                fn_02382AD8(lk);
                continue;
            }
            *(volatile unsigned int *)0x4000188 = v.w;
            fn_02382AD8(lk);
        }
    }
}

