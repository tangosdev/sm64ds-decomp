/* Naive concatenation diagnostic; not a production TU. */

/* ===== row 0238647C: 0238647C.c ===== */
extern unsigned char unk_3807B04[];
extern unsigned char unk_3807D44[];
void fn_0238647C(void) {
    int i = 0;
    unsigned char *e;
    int j;
    do {
        e = &unk_3807B04[i * 36];
        unk_3807B04[i * 36] = 0;
        e[2] = i;
        i += 1;
    } while (i < 16);
    j = 0;
    do {
        unk_3807D44[j << 6] &= ~1;
        j += 1;
    } while (j < 32);
}

/* ===== row 023863F0: 023863F0.c ===== */
#pragma opt_propagation off

extern unsigned char unk_3807B04[];
extern int dword_38075C0;
extern void fn_023859F8(unsigned char *);
extern void fn_0238579C(unsigned char *);

int fn_023863F0(int a1) {
    unsigned char *e;
    int i;
    int v2 = 0;
    i = v2;
    do {
        e = &unk_3807B04[i * 36];
        if (unk_3807B04[i * 36] != 0) {
            if (a1 != 0 && e[1] == 0)
                fn_023859F8(e);
            fn_0238579C(e);
            if (e[0] != 0)
                v2 |= 1 << i;
        }
        ++i;
    } while (i < 16);
    int result = dword_38075C0;
    if (result != 0)
        *(int *)(result + 4) = v2;
    return result;
}

/* ===== row 023862C0: 023862C0.c ===== */
#pragma opt_propagation off
extern unsigned char unk_3807B04[];
extern unsigned char unk_3807D44[];
extern int dword_38075C0;
extern void fn_0238592C(unsigned char *);
extern void fn_02385B24(unsigned char *, int);
extern int fn_02384B94(void);
extern void fn_02385BDC(unsigned char *);
extern void fn_02385BC8(unsigned char *, int, int);
extern void fn_02385EF0(int);
extern int fn_02385E78(unsigned char *);
extern int fn_02385E20(unsigned char *);

int fn_023862C0(int a1, int a2, int a3, int a4) {
    unsigned char *v4 = unk_3807B04;
    unsigned char *e;
    int v13;
    unsigned int v12;
    int ch;
    int ch2;
    int result;
    e = &v4[a1 * 36];
    if (v4[a1 * 36] != 0)
        fn_0238592C(e);
    fn_02385B24(e, a4);
    ch = fn_02384B94();
    if (ch >= 0) {
        unsigned char *v = &unk_3807D44[ch << 6];
        fn_02385BDC(v);
        fn_02385BC8(v, a2, a3);
        e[8] = ch;
        fn_02385EF0(*(int *)(v + 0x28));
        if (fn_02385E78(v) != 0xFE) {
            --*(int *)(v + 0x28);
        } else {
            v12 = (unsigned)(fn_02385E20(v) << 15) >> 16;
            v13 = 1;
            while (v12 != 0) {
                if ((v12 & 1) != 0) {
                    ch2 = fn_02384B94();
                    if (ch2 < 0)
                        break;
                    fn_02385BDC(&unk_3807D44[ch2 << 6]);
                    *(e + v13 + 8) = ch2;
                }
                ++v13;
                v12 = (v12 << 15) >> 16;
            }
        }
        e[0] = 1;
        result = dword_38075C0;
        if (result != 0) {
            int *p = (int *)(result + 4);
            result = *p | (1 << a1);
            *p = result;
        }
        return result;
    }
    return ch;
}

/* ===== row 02386260: 02386260.c ===== */
/* storage 0x02386260 runtime 0x037FE0F8 linked 0x60 wram ARM.
 * Release track index and clear its bit in the word at dword_38075C0+4.
 * Pool: unk_3807B04, dword_38075C0. */

extern unsigned char unk_3807B04[];
extern int fn_0238592C(char *entry);
extern int *dword_38075C0;

void fn_02386260(int index) {
    unsigned char *entry = unk_3807B04 + 36 * index;
    if (*entry != 0) {
        fn_0238592C((char *)entry);
        if (dword_38075C0 != 0)
            dword_38075C0[1] &= ~(1 << index);
    }
}

/* ===== row 02386204: 02386204.c ===== */
/* storage 0x02386204 runtime 0x037FE09C linked 0x5C wram ARM.
 * Store value in track byte 1. When it is nonzero, refresh all 16 channels.
 * Pool: unk_3807B04. */

extern unsigned char unk_3807B04[];
extern char *fn_023859CC(char *entry, int channel);
extern void fn_02385AB0(char *channel, char *entry, int arg);

void fn_02386204(int index, int value) {
    unsigned char *entry = unk_3807B04 + 36 * index;
    entry[1] = value;
    if (value != 0) {
        int channel;
        for (channel = 0; channel < 16; channel++) {
            char *p = fn_023859CC((char *)entry, channel);
            if (p != 0)
                fn_02385AB0(p, (char *)entry, 0x7F);
        }
    }
}

/* ===== row 02386170: 02386170.c ===== */
/* storage 0x02386170 runtime 0x037FE008 linked 0x94 wram ARM.
 * Per-track mute: for each set mask bit, fetch the channel entry, refresh it
 * when the mode is nonzero, then write bit 2 of its flags byte.
 * Pool: unk_3807B04. */

extern unsigned char unk_3807B04[];
extern char *fn_023859CC(char *entry, int channel); /* local extern: callee owned by another job, no header */
extern void fn_02385AB0(char *channel, char *entry, int arg); /* local extern: callee owned by another job, no header */

typedef struct {
    unsigned char active : 1;
    unsigned char : 1;
    unsigned char mute : 1;
    unsigned char : 5;
} TrackFlags;

void fn_02386170(int player, unsigned int trackMask, int muteMode) {
    unsigned char *ply = unk_3807B04 + 36 * player;
    TrackFlags *trk;
    int i;
    for (i = 0; i < 16 && trackMask != 0; i++, trackMask >>= 1) {
        if (trackMask & 1) {
            trk = (TrackFlags *)fn_023859CC((char *)ply, i);
            if (trk != 0) {
                if (muteMode != 0)
                    fn_02385AB0((char *)trk, (char *)ply, 0x7F);
                trk->mute = muteMode;
            }
        }
    }
}

/* ===== row 02386100: sndseq_86100_proto.c ===== */
/* Prototype for storage 0x02386100..0x02386170 (runtime 0x037FDF98).
 * SND_SetTrackAllocatableChannel(player, trackMask, channelMask).
 *
 * The retail body deliberately keeps channelMask/trackMask in r2/r3 across
 * the call to GetPlayerTrack (fn_023859CC), whose leaf body does not clobber
 * them.  The standalone b56 C pipeline always treats r0-r3 as call-clobbered,
 * so this control prototype keeps the instruction stream explicit while the C
 * shape is investigated.  Not enrolled in the tracked swap table.
 */
extern unsigned int unk_3807B04;
extern char *fn_023859CC(char *entry, int ch);

asm void fn_02386100(int player, unsigned int trackMask, unsigned int channelMask)
{
    stmfd sp!, {r4, lr}
    mov r3, r1
    ldr ip, [pc, #0x5c]
    mov r1, #0x24
    mla r4, r0, r1, ip
    mov ip, #0
    mov r0, r2, lsl #16
    mov r2, r0, lsr #16
    b @test
@loop:
    ands r0, r3, #1
    beq @next
    mov r0, r4
    mov r1, ip
    bl fn_023859CC
    cmp r0, #0
    strneh r2, [r0, #0x1e]
    ldrneb r1, [r0]
    orrne r1, r1, #0x80
    strneb r1, [r0]
@next:
    add ip, ip, #1
    mov r3, r3, lsr #1
@test:
    cmp ip, #0x10
    bge @done
    cmp r3, #0
    bne @loop
@done:
    ldmfd sp!, {r4, lr}
    bx lr
    dcd unk_3807B04
}

/* ===== row 02386068: 02386068.c ===== */
// NONMATCHING (ASM-STANDIN): byte-exact whole-function asm for a function that was C; no matching C yet
// @ 0x02386068 size 0x98 (runtime 0x037FDF00, wram)
// C tried by: AH16; asm taken from the AH16 branch.
/* storage 0x02386068 runtime 0x037FDF00 size 0x98 wram ARM.
 * For each live track in unk_3807B04, if a channel's word at +0x28
 * sits in [a1, a2], clear the track. Whole-asm: the track pointer and
 * the channel stay in r2 and r3 across the leaf, and a separate TU
 * spills every value live across an extern BL. */

extern unsigned char unk_3807B04[];
extern unsigned char *fn_023859CC(int a1, int a2);
extern int fn_0238592C(unsigned char *a1);

asm void fn_02386068(unsigned int a1, unsigned int a2) {
    stmfd sp!, {r4, r5, r6, r7, r8, r9, lr}
    sub sp, sp, #4
    mov r8, r0
    mov r7, r1
    mov r6, #0
    mov r4, r6
    ldr r5, =unk_3807B04
    mov r9, #0x24
outer:
    mul r0, r6, r9
    add r2, r5, r0
    ldrb r0, [r5, r0]
    cmp r0, #0
    beq next
    mov r3, r4
    b ichk
inner:
    mov r0, r2
    mov r1, r3
    bl fn_023859CC
    cmp r0, #0
    beq inc
    ldr r0, [r0, #0x28]
    cmp r8, r0
    bhi inc
    cmp r0, r7
    bhi inc
    mov r0, r2
    bl fn_0238592C
    b next
inc:
    add r3, r3, #1
ichk:
    cmp r3, #0x10
    blt inner
next:
    add r6, r6, #1
    cmp r6, #0x10
    blt outer
    add sp, sp, #4
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, lr}
    bx lr
}

/* ===== row 0238600C: 0238600C.c ===== */
/* storage 0x0238600C runtime 0x037FDEA4 linked 0x5C wram ARM.
 * Release every live track whose word at +0x20 lies in [lo, hi].
 * Pool: unk_3807B04. */

extern unsigned char unk_3807B04[];
extern int fn_0238592C(char *entry);

void fn_0238600C(unsigned int lo, unsigned int hi) {
    int i;
    for (i = 0; i < 16; i++) {
        unsigned char *entry = unk_3807B04 + 36 * i;
        if (*entry != 0) {
            unsigned int v = *(unsigned int *)(entry + 0x20);
            if (lo <= v && v <= hi)
                fn_0238592C((char *)entry);
        }
    }
}

/* ===== row 02385FC0: 02385FC0.c ===== */
/* storage 0x02385FC0 runtime 0x037FDE58 size 0x48 wram. One literal-pool data ref (unk_3807B04), no calls. */

extern char unk_3807B04[];

int fn_02385FC0(int a1, int a2, int a3, int a4) {
    char *v4 = unk_3807B04 + 36 * a1;
    switch (a4) {
    case 1:
        v4[a2] = a3;
        break;
    case 2:
        *(short *)&v4[a2] = a3;
        break;
    case 4:
        *(int *)&v4[a2] = a3;
        break;
    }
    return a1;
}

/* ===== row 02385F2C: sndseq_85F2C_proto.c ===== */
/* Prototype for storage 0x02385F2C..0x02385FC0 (runtime 0x037FDDC4).
 * SNDi_SetTrackParam(player, trackMask, offset, value, size).
 *
 * The retail body deliberately keeps offset/value in r2/r3 across the call to
 * GetPlayerTrack (fn_023859CC), whose leaf body does not clobber them.  The
 * standalone b56 C pipeline always treats r0-r3 as call-clobbered, so this
 * control prototype keeps the instruction stream explicit while the C shape is
 * investigated.  Not enrolled in the tracked swap table.
 */
extern unsigned int unk_3807B04;
extern char *fn_023859CC(char *entry, int ch);

asm void fn_02385F2C(int player, unsigned int trackMask, unsigned int offset,
                     unsigned int value, int size)
{
    stmfd sp!, {r4-r8, lr}
    mov r4, r1
    ldr ip, [sp, #0x18]
    ldr r5, [pc, #0x7c]
    mov r1, #0x24
    mla r8, r0, r1, r5
    mov r7, #0
    mov r0, r3, lsl #16
    mov r5, r0, lsr #16
    and r6, r3, #0xff
    b @test
@loop:
    ands r0, r4, #1
    beq @next
    mov r0, r8
    mov r1, r7
    bl fn_023859CC
    cmp r0, #0
    beq @next
    cmp ip, #1
    beq @store_byte
    cmp ip, #2
    beq @store_half
    cmp ip, #4
    streq r3, [r0, r2]
    b @next
@store_byte:
    strb r6, [r0, r2]
    b @next
@store_half:
    strh r5, [r0, r2]
@next:
    add r7, r7, #1
    mov r4, r4, lsr #1
@test:
    cmp r7, #0x10
    bge @done
    cmp r4, #0
    bne @loop
@done:
    ldmfd sp!, {r4-r8, lr}
    bx lr
    dcd unk_3807B04
}

/* ===== row 02385EF0: 02385EF0.c ===== */
/* storage 0x02385EF0 runtime 0x037FDD88 size 0x38 wram ARM.
 * Align pointer down to 4, publish it plus the next 4 words into unk_38075A8[6].
 * One literal-pool data ref (unk_38075A8), no calls. */

extern int unk_38075A8[];

int *fn_02385EF0(int *a1) {
    int *v1 = (int *)((unsigned int)a1 & ~3u);
    int *result = unk_38075A8;
    result[0] = (int)v1;
    result[1] = (int)(v1 + 4);
    result[2] = v1[0];
    result[3] = v1[1];
    result[4] = v1[2];
    result[5] = v1[3];
    return result;
}

/* ===== row 02385EA0: 02385EA0.c ===== */
/* storage 0x02385EA0 runtime 0x037FDD38 linked 0x50 wram ARM.
 * Byte from the 16-byte window fn_02385EF0 publishes at unk_38075A8.
 * Out of range, refresh the window from addr and then read.
 * Pool: unk_38075A8, byte_38075B0. */

extern int unk_38075A8[];
extern unsigned char byte_38075B0[];
extern int fn_02385EF0(unsigned int addr);

int fn_02385EA0(unsigned int addr) {
    if (addr < (unsigned int)unk_38075A8[0] || addr >= (unsigned int)unk_38075A8[1])
        fn_02385EF0(addr);
    return byte_38075B0[addr - (unsigned int)unk_38075A8[0]];
}

/* ===== row 02385E78: 02385E78.c ===== */
/* storage 0x02385E78 runtime 0x037FDD10 size 0x28 wram ARM.
 * One byte at the cursor stored at a1+0x28, then advance the cursor. */

extern int fn_02385EA0(unsigned int addr);

int fn_02385E78(int a1) {
    int value = fn_02385EA0(*(unsigned int *)(a1 + 0x28));
    ++*(int *)(a1 + 0x28);
    return value;
}

/* ===== row 02385E20: 02385E20.c ===== */
/* storage 0x02385E20 runtime 0x037FDCB8 size 0x58 wram ARM.
 * Two little-endian bytes at the cursor, returned as an unsigned halfword. */

extern int fn_02385EA0(unsigned int addr);

unsigned int fn_02385E20(int a1) {
    unsigned int *words = (unsigned int *)a1;
    int lo = fn_02385EA0(words[10]);
    ++*(int *)((char *)a1 + 40);
    unsigned int result = (unsigned short)(lo | (fn_02385EA0(words[10]) << 8));
    ++*(int *)((char *)a1 + 40);
    return result;
}

/* ===== row 02385DB4: 02385DB4.c ===== */
/* storage 0x02385DB4 runtime 0x037FDC4C size 0x6C wram ARM.
 * Three little-endian bytes at the cursor in words[10]. */

extern int fn_02385EA0(unsigned int addr);

int fn_02385DB4(int a1) {
    unsigned int *words = (unsigned int *)a1;
    int b0 = fn_02385EA0(words[10]);
    ++*(int *)((char *)a1 + 40);
    int pair = b0 | (fn_02385EA0(words[10]) << 8);
    ++*(int *)((char *)a1 + 40);
    int result = pair | (fn_02385EA0(words[10]) << 16);
    ++*(int *)((char *)a1 + 40);
    return result;
}

/* ===== row 02385D74: 02385D74.c ===== */
/* storage 0x02385D74 runtime 0x037FDC0C size 0x40 wram ARM.
 * 7-bit-group integer at the cursor in words[10]. The high bit continues. */

extern int fn_02385EA0(unsigned int addr);

int fn_02385D74(int a1) {
    unsigned int *words = (unsigned int *)a1;
    int acc = 0;
    int byte;
    do {
        byte = fn_02385EA0(words[10]);
        ++*(int *)((char *)a1 + 40);
        acc = (byte & 0x7F) | (acc << 7);
    } while (byte & 0x80);
    return acc;
}

/* ===== row 02385CCC: 02385CCC.c ===== */
/* storage 0x02385CCC runtime 0x037FDB64 size 0xA8 wram. */

extern int fn_02385E78(int stream);
extern int fn_02385E20(int stream);
extern int fn_02385D74(int stream);
extern int fn_02384BD8(int key, int index);
extern int fn_02383828(void);

int fn_02385CCC(int stream, int key, int kind) {
    int result;
    int low;
    int high;
    int span;
    int rnd;
    short *row;

    switch (kind) {
    case 0:
        result = fn_02385E78(stream);
        break;
    case 1:
        result = fn_02385E20(stream);
        break;
    case 2:
        result = fn_02385D74(stream);
        break;
    case 4:
        low = fn_02385E78(stream);
        row = (short *)fn_02384BD8(key, low);
        if (row != 0)
            result = *row;
        break;
    case 3:
        low = fn_02385E20(stream) << 16;
        high = (short)fn_02385E20(stream);
        rnd = fn_02383828();
        span = (high - (low >> 16) + 1) * rnd;
        high = span >> 16;
        result = high + (low >> 16);
        break;
    default:
        break;
    }
    return result;
}

/* ===== row 02385BDC: 02385BDC.c ===== */
/* storage 0x02385BDC runtime 0x037FDA74 size 0xF0 wram ARM.
 * Pool word is the constant 0xFFFF. */

extern void fn_02384124(int a1);

int fn_02385BDC(int a1) {
    volatile unsigned char *flags;
    int zero;

    zero = 0;
    *(int *)(a1 + 0x24) = zero;
    *(int *)(a1 + 0x28) = zero;
    flags = (volatile unsigned char *)a1;
    *flags |= 2;
    *flags &= ~4;
    *flags &= ~8;
    *flags &= ~0x10;
    *flags &= ~0x20;
    *flags |= 0x40;
    *flags &= ~0x80;
    *(unsigned char *)(a1 + 0x3b) = zero;
    *(unsigned short *)(a1 + 2) = zero;
    *(unsigned char *)(a1 + 0x12) = 64;
    *(unsigned char *)(a1 + 4) = 127;
    *(unsigned char *)(a1 + 5) = 127;
    *(unsigned short *)(a1 + 0xa) = zero;
    *(unsigned char *)(a1 + 8) = zero;
    *(unsigned char *)(a1 + 9) = zero;
    *(unsigned char *)(a1 + 6) = zero;
    *(unsigned short *)(a1 + 0xc) = zero;
    *(unsigned char *)(a1 + 0xe) = 255;
    *(unsigned char *)(a1 + 0xf) = 255;
    *(unsigned char *)(a1 + 0x10) = 255;
    *(unsigned char *)(a1 + 0x11) = 255;
    *(unsigned char *)(a1 + 7) = 2;
    *(unsigned char *)(a1 + 0x14) = 60;
    *(unsigned char *)(a1 + 0x15) = zero;
    *(unsigned short *)(a1 + 0x16) = zero;
    *(unsigned char *)(a1 + 0x13) = zero;
    *(unsigned short *)(a1 + 0x1e) = 0xFFFF;
    fn_02384124(a1 + 0x18);
    *(int *)(a1 + 0x20) = 0;
    *(int *)(a1 + 0x3c) = 0;
    return 0;
}

/* ===== row 02385BC8: 02385BC8.c ===== */
/* storage 0x02385BC8 runtime 0x037FDA60 size 0x14 wram ARM. No pool.
 * The end bound is read back after the store. */

int fn_02385BC8(int result, int a2, int a3) {
    ((volatile int *)result)[9] = a2;
    *(int *)(result + 0x28) = ((volatile int *)result)[9] + a3;
    return result;
}

/* ===== row 02385B24: 02385B24.c ===== */
/* storage 0x02385B24 runtime 0x037FD9BC linked 0xA4 wram ARM. */

extern int *volatile dat_38075C0;

int fn_02385B24(unsigned char *result, int arg) {
    int i;
    int *table;

    i = 0;
    result[1] = 0;
    *(int *)(result + 0x20) = arg;
    *(unsigned short *)(result + 0x18) = 120;
    *(unsigned short *)(result + 0x1a) = 0x100;
    *(unsigned short *)(result + 0x1c) = 0;
    result[5] = 127;
    *(unsigned short *)(result + 6) = 0;
    result[4] = 64;
    do {
        unsigned char *slot = result + i;
        slot[8] = 0xFF;
        i++;
    } while (i < 16);
    table = dat_38075C0;
    if (table != 0) {
        int j = 0;
        *(int *)((char *)table + 36 * result[2] + 0x40) = 0;
        do {
            *(short *)((char *)dat_38075C0 + 36 * result[2] + 2 * j + 0x20) = -1;
            j++;
        } while (j < 16);
    }
    return (int)result;
}

/* ===== row 02385AB0: 02385AB0.c ===== */
/* storage 0x02385AB0 runtime 0x037FD948 size 0x74 wram ARM. No pool. */

extern int fn_023857E0(int result, int a2);
extern int fn_02384508(int a1);
extern void fn_02384524(int a1, int a2);
extern void fn_02384518(int a1);
extern void fn_023843C0(int a1);

void fn_02385AB0(int a1, int a2, int a3) {
    int node;
    int arg;

    node = *(int *)(a1 + 0x3c);
    fn_023857E0(a1, a2);
    arg = a3 & 255;
    while (node != 0) {
        if (fn_02384508(node) != 0) {
            if (a3 >= 0)
                fn_02384524(node, arg);
            *(unsigned char *)(node + 0x22) = 1;
            fn_02384518(node);
        }
        fn_023843C0(node);
        node = *(int *)(node + 0x50);
    }
    *(int *)(a1 + 0x3c) = 0;
}

/* ===== row 023859F8: 023859F8.c ===== */
/* storage 0x023859F8 runtime 0x037FD890 linked 0xB8 wram ARM. */

extern int *dat_38075C0;
extern int fn_02384C1C(int voice);
extern void fn_0238592C(int voice);

int fn_023859F8(unsigned char *a1) {
    int count = 0;
    unsigned short *cursor = (unsigned short *)(a1 + 0x1c);
    int span;
    unsigned short *end;

    while (*(unsigned short *)(a1 + 0x1c) >= 0xF0) {
        *cursor -= 240;
        count++;
    }
    if (dat_38075C0 != 0)
        *(int *)((char *)dat_38075C0 + 0x40 + 36 * a1[2]) += count;
    while (count > 0) {
        if (fn_02384C1C((int)a1)) {
            fn_0238592C((int)a1);
            break;
        }
        count--;
    }
    span = *(unsigned short *)(a1 + 0x18) * *(unsigned short *)(a1 + 0x1a);
    end = (unsigned short *)(a1 + 0x1c);
    span = *end + (span >> 8);
    *end = span;
    return span;
}

/* ===== row 023859CC: 023859CC.c ===== */
/* storage 0x023859CC runtime 0x037FD864 size 0x2C wram ARM.
 * Pool word is dat_3807D44. */

extern unsigned char dat_3807D44[];

unsigned char *fn_023859CC(int a1, int a2) {
    int slot;

    if (a2 > 15)
        return 0;
    slot = *(unsigned char *)(a1 + a2 + 8);
    if (slot == 255)
        return 0;
    return &dat_3807D44[slot << 6];
}

/* ===== row 023859BC: 023859BC.c ===== */
/* storage 0x023859BC runtime 0x037FD854 size 0x10 wram ARM.
 * Tail call. Pool word is fn_02385AB0. */

extern int fn_02385AB0(int a1, int a2, int a3);

int fn_023859BC(int a1, int a2) {
    return fn_02385AB0(a1, a2, -1);
}

/* ===== row 02385968: 02385968.c ===== */
/* storage 0x02385968 runtime 0x037FD800 size 0x54 wram ARM.
 * Pool word is dat_3807D44. */

extern int fn_023859CC(int a1, int a2);
extern int fn_023859BC(int a1, int a2);
extern unsigned char dat_3807D44[];

int fn_02385968(int a1, int a2) {
    int result;
    unsigned char slot;

    result = fn_023859CC(a1, a2);
    if (result != 0) {
        fn_023859BC(result, a1);
        slot = *(unsigned char *)(a1 + 8 + a2);
        dat_3807D44[slot << 6] &= ~1;
        *(unsigned char *)(a1 + 8 + a2) = 255;
        return 255;
    }
    return result;
}

/* ===== row 0238592C: 0238592C.c ===== */
/* storage 0x0238592C runtime 0x037FD7C4 size 0x3C wram ARM. No pool. */

extern int fn_02385968(int a1, int a2);

int fn_0238592C(unsigned char *a1) {
    int i;

    for (i = 0; i < 16; i++)
        fn_02385968((int)a1, i);
    *a1 = 0;
    return 0;
}

/* ===== row 023858AC: 023858AC.c ===== */
/* storage 0x023858AC runtime 0x037FD744 size 0x80 wram ARM. SND channel unlink
 * (ChannelCallback tail): flag at +0x22, next at +0x50, head at +0x3C.
 * Struct fields defeat the head-address CSE; walk is SDK ChannelCallback shape. */

extern void fn_023843C0(int a1);

struct Node { char p[0x22]; unsigned char flag; char q[0x2D]; struct Node *next; };
struct Track { char p[0x3C]; struct Node *head; };

void fn_023858AC(struct Node *a1, int a2, struct Track *a3) {
    struct Node *cur;
    struct Node *nxt;
    if (a2 == 1) {
        a1->flag = 1;
        fn_023843C0((int)a1);
    } else if (a2 == 2) {
        a1->flag = 0;
        fn_023843C0((int)a1);
    }
    if (a3->head == a1) {
        a3->head = a1->next;
    } else {
        cur = a3->head;
        while ((nxt = cur->next) != 0) {
            if (nxt == a1) {
                cur->next = a1->next;
                return;
            }
            cur = nxt;
        }
    }
}

/* ===== row 023857E0: 023857E0.c ===== */
/* storage 0x023857E0 runtime 0x037FD678 linked 0xCC wram ARM. SND track-channel
 * update (TrackUpdateChannel): 5-term decibel sum, clamped pan, level pitch.
 * Sum order table4+table5+tableA2+shortA+shortA2; level is SDK 4-statement
 * pitch (v5=s6; *=u7<<6; >>=7; +=sC); w18/1A/1C are unsigned (LDRH). */

extern short dat_3805860[];
struct Chn {
    char _0[0xB];
    signed char pan;
    short vol;
    short level;
    char _10[0x28-0x10];
    short a, b, c;
    char _2E[0x50-0x2E];
    struct Chn *next;
};
struct Trk {
    char _0[4];
    unsigned char i4, i5;
    signed char s6;
    unsigned char u7;
    signed char p8, p9;
    short sA;
    short sC;
    char _0E[0x18-0x0E];
    unsigned short w18, w1A, w1C;
    char _1E[0x3C-0x1E];
    struct Chn *head;
};
struct A2 {
    char _0[5];
    unsigned char i5;
    short s6;
};

int fn_023857E0(struct Trk *result, struct A2 *a2) {
    struct Chn *v2;
    int v3;
    int v4;
    int v5;

    v2 = result->head;
    v3 = dat_3805860[result->i4] + dat_3805860[result->i5] + dat_3805860[a2->i5] + result->sA + a2->s6;
    v4 = result->p8 + result->p9;
    v5 = result->s6; v5 *= result->u7 << 6; v5 >>= 7; v5 += result->sC;
    if (v4 < -128) {
        v4 = -128;
    } else if (v4 > 127) {
        v4 = 127;
    }
    while (v2 != 0) {
        v2->vol = (short)v3;
        v2->level = (short)v5;
        v2->pan = (signed char)v4;
        v2->a = result->w18;
        v2->b = result->w1A;
        v2->c = result->w1C;
        v2 = v2->next;
    }
    return (int)result;
}

/* ===== row 0238579C: 0238579C.c ===== */
/* storage 0x0238579C runtime 0x037FD634 size 0x44 wram ARM. No pool. */

extern int fn_023859CC(int a1, int a2);
extern int fn_023857E0(int result, int a2);

int fn_0238579C(int a1) {
    int i;
    int result;

    for (i = 0; i < 16; i++) {
        result = fn_023859CC(a1, i);
        if (result != 0)
            result = fn_023857E0(result, a1);
    }
    return result;
}

/* ===== row 02385578: 02385578.c ===== */
/* storage 0x02385578 runtime 0x037FD410 linked 0x224 wram ARM. SND sequence
 * voice note-on (TrackPlayNote): tie-flag head check, inst-type switch
 * 1/4->0xFFFF 2->0x3F00 3->0xC000, length divide via _s32_div_f (/),
 * SND_AllocExChannel(..., ChannelCallback, track), SND_NoteOn, list
 * head-insert, envAttack/Decay/Sustain/Release 0xFF guards, portamento sweep.
 * Needs #pragma opt_propagation off for the prologue coloring; the k/t/ha/hb
 * head block (240*len5 split out, MUL/>>8 split around k) fuses into the
 * ROM's MLA with the MUL landing in R1. Pool: 0xFFFF + fn_023858AC. */

extern int fn_02386D18(int a1, int a2, int a3, void *a4);
extern int fn_02384AD4(int a1, int a2, int a3, void *a4, void *a5);
extern int fn_02386C10(int a1, int a2, int a3, int a4, int a5, void *a6);
extern int fn_023843C0(int *a1);
extern int fn_02384564(int result, int a2);
extern int fn_02384548(int a1, int a2);
extern int fn_02384540(int result, int a2);
extern int fn_02384524(int *a1, int a2);
extern int fn_023858AC(int a1);

#define BIT(x, s) (((unsigned int)(x) << (s)) >> 31)

struct Chn {
    char f0[8];
    unsigned char midiKey;
    unsigned char velocity;
    char fA[10];
    int sweepCounter;
    int sweepLength;
    char f1C[6];
    unsigned char priority;
    char f23[15];
    short sweepPitch;
    char f34[28];
    int next;
};

#pragma opt_propagation off
int fn_02385578(unsigned char *track, int player, int midiKey, unsigned char velocity, int length) {
    struct Chn *chn = 0;
    int v10;
    int v11;
    int k;
    int t;
    unsigned short ha;
    unsigned short hb;
    int result;
    int allowedChannels;
    int len;
    unsigned char inst[12];
    {
        int len5 = length;
        ha = *(unsigned short *)(player + 24);
        hb = *(unsigned short *)(player + 26);
        t = ha * hb;
        k = 240 * len5;
        v10 = t >> 8;
        v11 = (k + (v10 - 1)) / v10;
    }
    if (BIT(track[0], 28) != 0) {
        chn = *(struct Chn **)(track + 60);
        if (chn != 0) {
            chn->midiKey = (unsigned char)midiKey;
            chn->velocity = velocity;
        }
    }
    if (chn == 0) {
        result = fn_02386D18(*(int *)(player + 32), *(unsigned short *)(track + 2), midiKey, inst);
        if (result == 0)
            return result;
        result = inst[0];
        switch (result) {
        case 1:
        case 4:
            allowedChannels = 0xFFFF;
            break;
        case 2:
            allowedChannels = 0x3F00;
            break;
        case 3:
            allowedChannels = 0xC000;
            break;
        default:
            return result;
        }
        allowedChannels &= *(unsigned short *)(track + 30);
        result = fn_02384AD4(allowedChannels,
                             *(unsigned char *)(player + 4) + track[18],
                             BIT(track[0], 24),
                             (void *)fn_023858AC, track);
        chn = (struct Chn *)result;
        if (result == 0)
            return result;
        if (BIT(track[0], 28) != 0)
            len = 0;
        else
            len = v11;
        if (fn_02386C10((int)chn, midiKey, velocity, len, *(int *)(player + 32), inst) == 0) {
            chn->priority = 0;
            return fn_023843C0((int *)chn);
        }
        chn->next = *(int *)(track + 60);
        *(int *)(track + 60) = (int)chn;
    }
    if (track[14] != 0xFF)
        fn_02384564((int)chn, track[14]);
    if (track[15] != 0xFF)
        fn_02384548((int)chn, track[15]);
    if (track[16] != 0xFF)
        fn_02384540((int)chn, track[16]);
    if (track[17] != 0xFF)
        fn_02384524((int *)chn, track[17]);
    chn->sweepPitch = *(short *)(track + 22);
    if (BIT(track[0], 26) != 0)
        chn->sweepPitch += (short)((track[20] - midiKey) << 6);
    if (track[21] == 0) {
        chn->sweepLength = v11;
    } else {
        int swp = track[21] * track[21];
        int v19 = chn->sweepPitch;
        if (v19 < 0)
            v19 = -v19;
        swp *= v19;
        chn->sweepLength = swp >> 11;
    }
    chn->sweepCounter = 0;
    return 0;
}

/* ===== row 02384C98: 02384C98.c ===== */
#pragma exceptions off

/* storage 0x02384C98 runtime 0x037FCB30 size 0x8E0 wram ARM.
 * Sequence command interpreter: reads command bytes via fn_02385E78 and
 * varints via fn_02385CCC, dispatches on v7 & 0xF0. Jump tables at
 * 0xC0-0xD5 (byte param), 0xB0-0xBD (var ops), 0xFC-0xFF (flow). */

struct Seq {
    unsigned char f0:1, f1:1, f2:1, f3:1, f4:1, f5:1, f6:1, f7:1;
    unsigned char pad01;
    unsigned short f02;
    unsigned char f04, f05;
    signed char f06;
    unsigned char f07, f08;
    unsigned char pad09[5];
    unsigned char f0E, f0F, f10, f11, f12;
    signed char f13;
    unsigned char f14, f15;
    unsigned short f16;
    unsigned char f18, f19, f1A, f1B;
    unsigned short f1C;
    unsigned char pad1E[2];
    int f20;
    int f24;
    int f28;
    int f2C[3];
    unsigned char f38[3];
    unsigned char f3B;
    int f3C;
};

extern int fn_02385E78(struct Seq *);
extern void fn_02385EF0(int);
extern int fn_02385CCC(struct Seq *, unsigned char *, int);
extern void fn_02385578(struct Seq *, unsigned char *, int, int, int);
extern void fn_02385AB0(struct Seq *, unsigned char *, int);
extern int fn_02385DB4(struct Seq *);
extern int fn_023859CC(unsigned char *, int);
extern void fn_023859BC(int, unsigned char *);
extern void fn_02385BC8(int, int, int);
extern int fn_02384BD8(unsigned char *, int);
extern int fn_02383828(void);
extern int fn_0238D594(int, int);

int fn_02384C98(struct Seq *a1, unsigned char *a2) {
    int v5, v7, v6, v9, v10, v13, v14, v15, v16, v18, v19;
    int v11, v24, v26, v29, v32, v33, v34;
    unsigned char v31;
    volatile union {
        unsigned char u;
        signed char s;
    } v35;
    short *v27;
    unsigned char *v30;

    if (a1->f4) {
        if (a1->f3C != 0)
            return 0;
        a1->f4 = 0;
    }
    if (a1->f20 > 0 && --a1->f20 > 0)
        return 0;
    fn_02385EF0(a1->f28);

    while (a1->f20 == 0 && !a1->f4) {
        v5 = 0;
        v6 = 1;
        v7 = fn_02385E78(a1);
        if (v7 == 0xA2) {
            v7 = fn_02385E78(a1);
            v6 = a1->f6;
        }
        if (v7 == 0xA0) {
            v7 = fn_02385E78(a1);
            v32 = 3;
            v5 = 1;
        }
        if (v7 == 0xA1) {
            v7 = fn_02385E78(a1);
            v32 = 4;
            v5 = 1;
        }
        if (!(v7 & 0x80)) {
            v33 = fn_02385E78(a1);
            v9 = fn_02385CCC(a1, a2, v5 ? v32 : 2);
            v10 = v7 + a1->f13;
            if (v6 != 0) {
                if (v10 < 0)
                    v10 = 0;
                else if (v10 > 0x7F)
                    v10 = 0x7F;
                if (!a1->f2)
                    fn_02385578(a1, a2, v10, v33, v9);
                a1->f14 = v10;
                if (a1->f1) {
                    a1->f20 = v9;
                    if (v9 == 0)
                        a1->f4 = 1;
                }
            }
            continue;
        }
        v11 = v7 & 0xF0;
        switch (v11) {
        case 0x80:
            v13 = fn_02385CCC(a1, a2, v5 ? v32 : 2);
            if (v6 != 0) {
                switch (v7) {
                case 0x80:
                    a1->f20 = v13;
                    break;
                case 0x81:
                    if (v13 < 0x10000)
                        a1->f02 = v13;
                    break;
                }
            }
            break;
        case 0x90:
            switch (v7) {
            case 0x93:
                v14 = fn_02385E78(a1);
                v15 = fn_02385DB4(a1);
                if (v6 != 0) {
                    v16 = fn_023859CC(a2, v14);
                    if (v16 != 0 && v16 != (int)a1) {
                        fn_023859BC(v16, a2);
                        fn_02385BC8(v16, a1->f24, v15);
                    }
                }
                break;
            case 0x94:
                v18 = fn_02385DB4(a1);
                if (v6 != 0)
                    a1->f28 = a1->f24 + v18;
                break;
            case 0x95:
                v19 = fn_02385DB4(a1);
                if (v6 != 0 && a1->f3B < 3) {
                    a1->f2C[a1->f3B] = a1->f28;
                    ++a1->f3B;
                    a1->f28 = a1->f24 + v19;
                }
                break;
            }
            break;
        case 0xC0:
        case 0xD0:
            v35.u = fn_02385CCC(a1, a2, v5 ? v32 : 0);
            if (v6 != 0) {
                switch (v7) {
                case 0xC1:
                    a1->f04 = v35.u;
                    break;
                case 0xD5:
                    a1->f05 = v35.u;
                    break;
                case 0xC2:
                    a2[5] = v35.u;
                    break;
                case 0xC5:
                    a1->f07 = v35.u;
                    break;
                case 0xC6:
                    a1->f12 = v35.u;
                    break;
                case 0xC7:
                    a1->f1 = v35.u;
                    break;
                case 0xCF:
                    a1->f15 = v35.u;
                    break;
                case 0xCA:
                    a1->f1A = v35.u;
                    break;
                case 0xCB:
                    a1->f19 = v35.u;
                    break;
                case 0xCC:
                    a1->f18 = v35.u;
                    break;
                case 0xCD:
                    a1->f1B = v35.u;
                    break;
                case 0xD0:
                    a1->f0E = v35.u;
                    break;
                case 0xD1:
                    a1->f0F = v35.u;
                    break;
                case 0xD2:
                    a1->f10 = v35.u;
                    break;
                case 0xD3:
                    a1->f11 = v35.u;
                    break;
                case 0xD4:
                    if (a1->f3B < 3) {
                        a1->f2C[a1->f3B] = a1->f28;
                        a1->f38[a1->f3B] = v35.u;
                        ++a1->f3B;
                    }
                    break;
                case 0xC8:
                    a1->f3 = v35.u;
                    fn_02385AB0(a1, a2, -1);
                    break;
                case 0xC9:
                    a1->f14 = v35.u + a1->f13;
                    a1->f5 = 1;
                    fn_02385AB0(a1, a2, -1);
                    break;
                case 0xCE:
                    a1->f5 = v35.u;
                    fn_02385AB0(a1, a2, -1);
                    break;
                case 0xC3:
                    a1->f13 = v35.s;
                    break;
                case 0xC4:
                    a1->f06 = v35.s;
                    break;
                case 0xC0:
                    a1->f08 = v35.u - 0x40;
                    break;
                }
            }
            break;
        case 0xE0:
            v24 = (short)fn_02385CCC(a1, a2, v5 ? v32 : 1);
            if (v6 != 0) {
                switch (v7) {
                case 0xE1:
                    *(unsigned short *)(a2 + 0x18) = v24;
                    break;
                case 0xE0:
                    a1->f1C = v24;
                    break;
                case 0xE3:
                    a1->f16 = v24;
                    break;
                }
            }
            break;
        case 0xB0:
            v34 = fn_02385E78(a1);
            v26 = (short)fn_02385CCC(a1, a2, v5 ? v32 : 1);
            v27 = (short *)fn_02384BD8(a2, v34);
            if (v6 != 0 && v27 != 0) {
                switch (v7) {
                case 0xB0:
                    *v27 = v26;
                    break;
                case 0xB1:
                    *v27 += v26;
                    break;
                case 0xB2:
                    *v27 -= v26;
                    break;
                case 0xB3:
                    *v27 *= v26;
                    break;
                case 0xB4:
                    if (v26 != 0)
                        *v27 = fn_0238D594(*v27, v26);
                    break;
                case 0xB5:
                    if (v26 >= 0)
                        *v27 <<= v26;
                    else
                        *v27 >>= -v26;
                    break;
                case 0xB6:
                    v29 = fn_02383828();
                    *v27 = (v29 * (v26 + 1)) >> 16;
                    break;
                case 0xB8:
                    a1->f6 = *v27 == v26;
                    break;
                case 0xB9:
                    a1->f6 = *v27 >= v26;
                    break;
                case 0xBA:
                    a1->f6 = *v27 > v26;
                    break;
                case 0xBB:
                    a1->f6 = *v27 <= v26;
                    break;
                case 0xBC:
                    a1->f6 = *v27 < v26;
                    break;
                case 0xBD:
                    a1->f6 = *v27 != v26;
                    break;
                }
            }
            break;
        case 0xF0:
            if (v6 != 0) {
                switch (v7) {
                case 0xFD:
                    if (a1->f3B != 0)
                        a1->f28 = a1->f2C[--a1->f3B];
                    continue;
                case 0xFC:
                    if (a1->f3B != 0) {
                        v30 = (unsigned char *)a1 + (a1->f3B - 1);
                        v31 = v30[0x38];
                        if (v31 != 0 && --v31 == 0) {
                            --a1->f3B;
                        } else {
                            v30[0x38] = v31;
                            a1->f28 = a1->f2C[a1->f3B - 1];
                        }
                    }
                    continue;
                case 0xFE:
                    continue;
                case 0xFF:
                    return -1;
                }
            }
            break;
        }
        continue;
    }
    return 0;
}

/* ===== row 02384C1C: 02384C1C.c ===== */
#pragma exceptions off

/* storage 0x02384C1C runtime 0x037FCAB4 size 0x7C wram ARM.
 * Calls fn_023859CC, fn_02384C98 (this pack), fn_02385968. No pool. */

extern int fn_023859CC(int, int);
extern int fn_02384C98(int, int);
extern void fn_02385968(int, int);

int fn_02384C1C(int a1) {
    int v2 = 0;
    int i;
    for (i = 0; i < 16; ++i) {
        int v4 = fn_023859CC(a1, i);
        if (v4 != 0 && *(int *)(v4 + 40) != 0) {
            if (fn_02384C98(v4, a1) != 0)
                fn_02385968(a1, i);
            else
                v2 = 1;
        }
    }
    return v2 == 0;
}

/* ===== row 02384BD8: 02384BD8.c ===== */
/* storage 0x02384BD8 runtime 0x037FCA70 size 0x40 wram ARM.
 * Pool: =dword_38075C0 (abs32, dereferenced). Predicated GE half. */

extern int dword_38075C0;

int fn_02384BD8(int a1, int a2) {
    int v2 = dword_38075C0;
    if (v2 == 0)
        return 0;
    if (a2 < 16)
        return v2 + 32 + 36 * *(unsigned char *)(a1 + 2) + 2 * a2;
    return v2 + 608 + 2 * (a2 - 16);
}

/* ===== row 02384B94: 02384B94.c ===== */
/* storage 0x02384B94 runtime 0x037FCA2C size 0x40 wram ARM.
 * Pool: =arr_3807D44 (abs32). Bit0 bitfield: lsl/lsr test + bic/orr RMW. */

extern unsigned char arr_3807D44[];

struct Rec { unsigned char f : 1; };

int fn_02384B94(void) {
    int result;
    for (result = 0; result < 32; ++result) {
        struct Rec *p = (struct Rec *)&arr_3807D44[64 * result];
        if (p->f == 0) {
            p->f = 1;
            return result;
        }
    }
    return -1;
}
