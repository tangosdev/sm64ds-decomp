/* ARM7 touch-panel sampling prototype.  Definitions are in reverse storage
 * order because mwccarm emits one .text section per function in reverse
 * source order. */

typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef union TpSample {
    struct {
        u32 x:12;
        u32 y:12;
        u32 touch:1;
        u32 validity:2;
        u32 unk27:5;
    } bits;
    u16 halves[2];
    u32 word;
} TpSample;

/* tp-sampling state flag (coined name). */
static u16 TPXi_SamplingState;
#define unk_38094D8 TPXi_SamplingState
extern void EXIi_SelectRcnt(int a1);
extern void fn_02388CD8(int a1);
extern void OS_Terminate(void);

int fn_02389288(void);
int fn_02388F44(u16 *out, s32 range, s32 count, s32 axis);
void fn_02388CE8(TpSample *sample, s32 range, s32 count);

int fn_02389288(void) {
    EXIi_SelectRcnt(0x8000);
    {
        volatile unsigned short *p = (volatile unsigned short *)0x40001C0;
        int lo = 1;
        while ((*p & 0x80) != 0)
            fn_02388CD8(lo);
        *p = 0x8A01;
        *(volatile unsigned short *)0x40001C2 = 132;
    }
    {
        volatile unsigned short *p = (volatile unsigned short *)0x40001C0;
        int lo = 1;
        while ((*p & 0x80) != 0)
            fn_02388CD8(lo);
        *(volatile unsigned short *)0x40001C2 = 0;
    }
    {
        volatile unsigned short *p = (volatile unsigned short *)0x40001C0;
        int lo = 1;
        while ((*p & 0x80) != 0)
            fn_02388CD8(lo);
        *p = 0x8201;
        *(volatile unsigned short *)0x40001C2 = 0;
    }
    {
        volatile unsigned short *p = (volatile unsigned short *)0x40001C0;
        int lo = 1;
        while ((*p & 0x80) != 0)
            fn_02388CD8(lo);
        if (unk_38094D8 == 0)
            return (*(volatile unsigned short *)0x4000136 & 0x40) == 0;
        if ((*(volatile unsigned short *)0x4000136 & 0x40) == 0)
            return 1;
        *p = 0x8A01;
        *(volatile unsigned short *)0x40001C2 = 132;
    }
    {
        volatile unsigned short *p = (volatile unsigned short *)0x40001C0;
        int lo = 1;
        while ((*p & 0x80) != 0)
            fn_02388CD8(lo);
        *(volatile unsigned short *)0x40001C2 = 0;
    }
    {
        volatile unsigned short *p = (volatile unsigned short *)0x40001C0;
        int lo = 1;
        while ((*p & 0x80) != 0)
            fn_02388CD8(lo);
        *p = 0x8201;
        *(volatile unsigned short *)0x40001C2 = 0;
    }
    {
        volatile unsigned short *p = (volatile unsigned short *)0x40001C0;
        int lo = 1;
        while ((*p & 0x80) != 0)
            fn_02388CD8(lo);
        return (*(volatile unsigned short *)0x4000136 & 0x40) ? 0 : 2;
    }
}

int fn_02388F44(u16 *out, s32 range, s32 count, s32 axis) {
    int i;
    int error;
    int command8;
    int neg;
    int command;
    int sample;
    int values[2];
    volatile unsigned short *ctrl;
    volatile unsigned short *data;

    if (axis == 0) {
        command = 0xD1;
        error = 1;
    } else {
        command = 0x91;
        error = 2;
    }

    ctrl = (volatile unsigned short *)0x40001C0;
    while ((*ctrl & 0x80) != 0)
        fn_02388CD8(1);
    *ctrl = 0x8A01;
    command8 = command & 0xFF;
    data = (volatile unsigned short *)0x40001C2;
    *data = command8;

    while ((*ctrl & 0x80) != 0)
        fn_02388CD8(1);
    *data = 0;

    ctrl = (volatile unsigned short *)0x40001C0;
    while ((*ctrl & 0x80) != 0)
        fn_02388CD8(1);

    data = (volatile unsigned short *)0x40001C2;
    values[0] = (int)(((*data & 0xFFu) << 16) >> 8);
    *data = command8;

    ctrl = (volatile unsigned short *)0x40001C0;
    while ((*ctrl & 0x80) != 0)
        fn_02388CD8(1);

    {
        unsigned short b = (unsigned short)(*data & 0xFF);
        values[0] = values[0] | b;
        values[0] = (values[0] & 0x7FF8) >> 3;
        *data = 0;
    }

    ctrl = (volatile unsigned short *)0x40001C0;
    while ((*ctrl & 0x80) != 0)
        fn_02388CD8(1);

    data = (volatile unsigned short *)0x40001C2;
    values[1] = (int)(((*data & 0xFFu) << 16) >> 8);
    *data = command8;

    ctrl = (volatile unsigned short *)0x40001C0;
    while ((*ctrl & 0x80) != 0)
        fn_02388CD8(1);

    {
        unsigned short b = (unsigned short)(*data & 0xFF);
        values[1] = values[1] | b;
        values[1] = (values[1] & 0x7FF8) >> 3;
    }

    if (count == 0) {
        *out = (unsigned short)((values[0] + values[1]) >> 1);
        error = 0;
    }

    i = 0;
    neg = -range;
    while (i < count) {
        data = (volatile unsigned short *)0x40001C2;
        *data = 0;
        ctrl = (volatile unsigned short *)0x40001C0;
        while ((*ctrl & 0x80) != 0)
            fn_02388CD8(1);
        {
            int hi = (int)(((*data & 0xFFu) << 16) >> 8);
            *data = command8;
            while ((*ctrl & 0x80) != 0)
                fn_02388CD8(1);
            {
                unsigned shifted = (*data & 0xFFu) << 16;
                int merged = hi | (shifted >> 16);
                merged &= 0x7FF8;
                sample = merged >> 3;
                if (values[0] - (merged >> 3) >= neg && values[0] - (merged >> 3) <= range) {
                    if (values[1] - sample >= neg && values[1] - sample <= range) {
                        *out = (unsigned short)((sample + values[(i + 1) % 2]) >> 1);
                        error = 0;
                        break;
                    }
                }
            }
        }
        {
            values[i % 2] = sample;
        }
        i++;
    }
    if (error != 0)
        *out = (unsigned short)((values[0] + values[1]) >> 1);

    ctrl = (volatile unsigned short *)0x40001C0;
    *ctrl = 0x8201;
    data = (volatile unsigned short *)0x40001C2;
    *data = 0;
    while ((*ctrl & 0x80) != 0)
        fn_02388CD8(1);
    *out = (unsigned short)(*out & ~7);
    return error;
}

void fn_02388CE8(TpSample *sample, s32 range, s32 count) {
    u16 value;
    s32 magnitude = range;
    s32 touch;
    if (range < 0)
        magnitude = -magnitude;
    touch = fn_02389288();
    if (touch == 0) {
        sample->bits.x = 0;
        sample->bits.y = 0;
        sample->bits.touch = 0;
        sample->bits.validity = 3;
        unk_38094D8 = 0;
        return;
    }
    sample->bits.validity = fn_02388F44(&value, magnitude, count, 0);
    sample->bits.x = value;
    if (fn_02388F44(&value, magnitude, count, 1) == 2) {
        if (sample->bits.validity == 1)
            sample->bits.validity = 3;
        else
            sample->bits.validity = 2;
    }
    sample->bits.y = value;
    *(volatile u16 *)0x40001C0 = 0x8A01;
    {
        s32 i = 0;
        do {
            *(volatile u16 *)0x40001C2 = 0;
            while (*(volatile u16 *)0x40001C0 & 0x80)
                fn_02388CD8(1);
            i++;
        } while (i < 12);
    }
    *(volatile u16 *)0x40001C0 = 0x8201;
    *(volatile u16 *)0x40001C2 = 0;
    while (*(volatile u16 *)0x40001C0 & 0x80)
        fn_02388CD8(1);
    if (touch == 2)
        sample->bits.validity = 3;
    switch (fn_02389288()) {
    case 2:
        sample->bits.touch = 1;
        sample->bits.validity = 3;
        unk_38094D8 = 0;
        break;
    case 1:
        sample->bits.touch = 1;
        unk_38094D8 = 1;
        break;
    case 0:
        sample->bits.touch = 0;
        unk_38094D8 = 0;
        break;
    default:
        OS_Terminate();
        break;
    }
}
