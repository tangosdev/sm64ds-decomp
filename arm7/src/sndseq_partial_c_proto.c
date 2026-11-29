/* Partial SND sequence-player TU prototype: contiguous rows 0x023859CC..0x02386204.
 * Reverse source order follows the retail placement.  The two former holes and
 * SND_InvalidateSeq use genuine C shapes adapted from HG sound_seq_player.c.
 */
extern unsigned char unk_3807B04[];
extern unsigned char dat_3807D44[];
extern int unk_38075A8[];
extern unsigned char byte_38075B0[];
extern int *dat_38075C0;

extern int fn_0238592C(int player);
extern int fn_023857E0(int result, int a2);
extern int fn_02384508(int node);
extern void fn_02384524(int node, int arg);
extern void fn_02384518(int node);
extern void fn_023843C0(int node);
extern void fn_02384124(int a1);
extern int fn_02384BD8(int key, int index);
extern int fn_02383828(void);
extern int fn_02384C1C(int voice);

unsigned char *fn_023859CC(int player, int index);
int fn_023859F8(unsigned char *player);
void fn_02385AB0(int track, int player, int release);
int fn_02385B24(unsigned char *player, int bank);
int fn_02385BC8(int track, int base, int offset);
int fn_02385BDC(int track);
int fn_02385CCC(int track, int player, int type);
int fn_02385D74(int track);
int fn_02385DB4(int track);
unsigned int fn_02385E20(int track);
int fn_02385E78(int track);
int fn_02385EA0(unsigned int addr);
int *fn_02385EF0(unsigned int addr);
void fn_02385F2C(int player, unsigned int trackMask, unsigned int offset, unsigned int value, int size);
int fn_02385FC0(int player, int offset, int value, int size);
void fn_0238600C(unsigned int lo, unsigned int hi);
void fn_02386068(unsigned int start, unsigned int end);
void fn_02386100(int player, unsigned int trackMask, unsigned int channelMask);
void fn_02386170(int player, unsigned int trackMask, int muteMode);

/* ===== row 02386170: 02386170.c ===== */
/* storage 0x02386170 runtime 0x037FE008 linked 0x94 wram ARM.
 * Per-track mute: for each set mask bit, fetch the channel entry, refresh it
 * when the mode is nonzero, then write bit 2 of its flags byte.
 * Pool: unk_3807B04. */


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
            trk = (TrackFlags *)fn_023859CC((int)ply, i);
            if (trk != 0) {
                if (muteMode != 0)
                    fn_02385AB0((int)trk, (int)ply, 0x7F);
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

void fn_02386100(int player, unsigned int trackMask, unsigned int channelMask) {
    int i;
    unsigned char *ply = unk_3807B04 + 36 * player;
    for (i = 0; i < 16 && trackMask != 0; i++, trackMask >>= 1) {
        if ((trackMask & 1) != 0) {
            unsigned char *trk = fn_023859CC((int)ply, i);
            if (trk != 0) {
                *(unsigned short *)(trk + 0x1e) = (unsigned short)channelMask;
                *trk |= 0x80;
            }
        }
    }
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


void fn_02386068(unsigned int start, unsigned int end) {
    int i;
    int j;
    for (i = 0; i < 16; i++) {
        unsigned char *ply = unk_3807B04 + 36 * i;
        if (*ply == 0)
            continue;
        for (j = 0; j < 16; j++) {
            unsigned char *trk = fn_023859CC((int)ply, j);
            unsigned int cur;
            if (trk == 0)
                continue;
            cur = *(unsigned int *)(trk + 0x28);
            if (start <= cur && cur <= end) {
                fn_0238592C((int)ply);
                break;
            }
        }
    }
}

/* ===== row 0238600C: 0238600C.c ===== */
/* storage 0x0238600C runtime 0x037FDEA4 linked 0x5C wram ARM.
 * Release every live track whose word at +0x20 lies in [lo, hi].
 * Pool: unk_3807B04. */


void fn_0238600C(unsigned int lo, unsigned int hi) {
    int i;
    for (i = 0; i < 16; i++) {
        unsigned char *entry = unk_3807B04 + 36 * i;
        if (*entry != 0) {
            unsigned int v = *(unsigned int *)(entry + 0x20);
            if (lo <= v && v <= hi)
                fn_0238592C((int)entry);
        }
    }
}

/* ===== row 02385FC0: 02385FC0.c ===== */
/* storage 0x02385FC0 runtime 0x037FDE58 size 0x48 wram. One literal-pool data ref (unk_3807B04), no calls. */


int fn_02385FC0(int a1, int a2, int a3, int a4) {
    unsigned char *v4 = unk_3807B04 + 36 * a1;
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

void fn_02385F2C(int player, unsigned int trackMask, unsigned int offset,
                 unsigned int value, int size) {
    int i;
    unsigned char *ply = unk_3807B04 + 36 * player;
    for (i = 0; i < 16 && trackMask != 0; i++, trackMask >>= 1) {
        if ((trackMask & 1) != 0) {
            unsigned char *trk = fn_023859CC((int)ply, i);
            if (trk != 0) {
                switch (size) {
                case 1:
                    *(unsigned char *)(trk + offset) = (unsigned char)value;
                    break;
                case 2:
                    *(unsigned short *)(trk + offset) = (unsigned short)value;
                    break;
                case 4:
                    *(unsigned int *)(trk + offset) = value;
                    break;
                }
            }
        }
    }
}

/* ===== row 02385EF0: 02385EF0.c ===== */
/* storage 0x02385EF0 runtime 0x037FDD88 size 0x38 wram ARM.
 * Align pointer down to 4, publish it plus the next 4 words into unk_38075A8[6].
 * One literal-pool data ref (unk_38075A8), no calls. */


int *fn_02385EF0(unsigned int a1) {
    int *v1 = (int *)(a1 & ~3u);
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


int fn_02385EA0(unsigned int addr) {
    if (addr < (unsigned int)unk_38075A8[0] || addr >= (unsigned int)unk_38075A8[1])
        fn_02385EF0(addr);
    return byte_38075B0[addr - (unsigned int)unk_38075A8[0]];
}

/* ===== row 02385E78: 02385E78.c ===== */
/* storage 0x02385E78 runtime 0x037FDD10 size 0x28 wram ARM.
 * One byte at the cursor stored at a1+0x28, then advance the cursor. */


int fn_02385E78(int a1) {
    int value = fn_02385EA0(*(unsigned int *)(a1 + 0x28));
    ++*(int *)(a1 + 0x28);
    return value;
}

/* ===== row 02385E20: 02385E20.c ===== */
/* storage 0x02385E20 runtime 0x037FDCB8 size 0x58 wram ARM.
 * Two little-endian bytes at the cursor, returned as an unsigned halfword. */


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


unsigned char *fn_023859CC(int a1, int a2) {
    int slot;

    if (a2 > 15)
        return 0;
    slot = *(unsigned char *)(a1 + a2 + 8);
    if (slot == 255)
        return 0;
    return &dat_3807D44[slot << 6];
}
