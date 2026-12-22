//cpp
/* Message talk window: EndTalk and PrepareTalk, the three control-code
 * handlers in MSG_GEN_TEXT_FUNCS, the glyph blitters and the line layout
 * pass, then UpdateWindow (the open/close wipe) and Update (the per-frame
 * state machine). The run is 0x0201ab04..0x0201cb2c.
 *
 * leftovers:
 * - defer_codegen is off so this file emits in source order. The definitions
 *   run ROM-ascending.
 * - The G2/G2S getters are declared locally in their namespaces. No
 *   header declares them yet.
 * - gCurrentMsgText is u8 * here. Message.cpp spells the same word int, for
 *   the cursor arithmetic it does there. This TU only reads bytes.
 * - MsgTextChar is local. The bytes at gCurrentMsgText are the text cursor,
 *   and no header describes them.
 * - The ROM has no English name for these helpers. The named ones are
 *   read off their bodies and callers; the func_ ones have no evidence yet.
 */

#pragma defer_codegen off
#include "types.h"
#include "nitro/hw/registers.h"
#include "Message.h"
#include "MessageBank.h"
#include "PlayerInput.h"
#include "private/controller_input.h"
#include "SaveData.h"
#include "Sound.h"

extern "C" {
extern u8 gSubScreenLayers;
extern u8 gMainScreenLayers;
/* The message box rectangle: see the comment at Message.cpp's definitions. */
extern u8 gMsgBoxWinTop;
extern u8 gMsgBoxLeft;
extern u8 gMsgBoxWinLeft;
extern u8 gMsgLineOffsetX;
extern u8 data_0209d660;
extern u8 data_0209d664; /* nonzero while a dialogue box is up */
extern u8 data_0209d668;
extern u8 gMsgAdvanceRequested;
extern u8 gIsMessageDisappearing;
extern u8 data_0209d674;
extern u8 gMsgGlyphShift;
extern u8 gMsgBoxOpenStep;
extern u8 gMessageResult;
/* The line a horizontal (mode 1) choice sits on: AddChoice's arg 0 records
   the current line, and state 4 draws the cursor on it. */
extern u8 gMsgChoiceLine;
/* The answer cursor. AddChoice uses it to count the choices as they are
   recorded; entering a choice state resets it to 0, the D-pad and stylus move
   it, and confirming stores it + 1 in gMessageResult. */
extern u8 gMsgChoiceIndex;
extern u8 data_0209d690;
extern u8 data_0209d694;
extern u8 data_0209d698;
extern u8 data_0209d69c;
extern u8 data_0209d6a0;
extern u8 gMsgLineGlyphCount;
extern u8 data_0209d6a8;
extern u8 data_0209d6ac;
extern u8 gMsgLineWidth;
extern u8 data_0209d6b4;
extern u8 data_0209d6b8;
extern u8 data_0209d6bc;
extern u8 data_0209d6c0;
extern u8 gMsgBoxStyle; /* the box style: see Message.cpp */
extern u8 gMsgBoxCenterY;
extern u8 gMsgBoxTop;
extern u8 gMsgBoxCenterX;
extern s16 data_0209d6d8;
extern s16 data_0209d6dc;
extern u16 data_0209d6e0;
/* Where each choice's cursor goes, recorded by AddChoice: the x column for a
   mode-1 (horizontal) choice, which state 4 reads, or the line for modes 2 and
   3, which states 5 and 6 read. */
extern u8 gMsgChoicePositions[];
extern u8 *gCurrentMsgEntry;
extern u8 *gCurrentMsgText;
extern void *data_0209d6f8;
extern int data_0209d700;
extern int data_0209d704;
extern u8 data_0209d710[];
extern int data_0209d74c[];
extern s32 gFrameStep;
/* Place values the decimal number printer divides by. */
u16 gPowersOfTen[4] = {100, 10, 1, 0};
/* Star-glyph pairs AddCharPair emits for the star-count print. */
u8 data_0208ee6c[8] = {242, 244, 246, 248, 250, 252, 254, 0};
/* Digit glyphs the decimal prints index, ten digits and two pad bytes. */
/* Text-code handlers. Index 0 is reached as (table + idx)[-1] from state 1.
   Declared before the same-sized digit row: mwccarm emits that pair reversed. */
void (*MSG_GEN_TEXT_FUNCS[3])(void) = {
    (void (*)(void))&Message::AddNumber,
    (void (*)(void))&Message::AddChoice,
    (void (*)(void))&Message::AddCharPair,
};
u8 gDigitGlyphs[12] __attribute__((aligned(4))) = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0};
/* Row masks for the glyph blit: a growing low-nibble mask, its complement
   shifted down from the top, and the 1/3/5/7/9/b/d/f stripe. */
int data_0208ee8c[8] = {
    0x00000000, 0x0000000f, 0x000000ff, 0x00000fff, 0x0000ffff, 0x000fffff, 0x00ffffff, 0x0fffffff,
};
int data_0208eeac[8] = {
    0xffffffff, 0xfffffff0, 0xffffff00, 0xfffff000, 0xffff0000, 0xfff00000, 0xff000000, 0xf0000000,
};
int data_0208eecc[8] = {
    0xffffffff, 0xdddddddd, 0xbbbbbbbb, 0x99999999, 0x77777777, 0x55555555, 0x33333333, 0x11111111,
};
extern u8 data_0208f074[];
extern u8 data_0208f174[];
extern u32 gNextActorUpdateMask;
extern u8 gGameMode;
extern ControllerInput data_0209f498[];
extern u16 data_020a0e5a[];
extern s32 gGlobalTimer;
extern struct OamAttr data_ov002_0210c390;
extern struct OamAttr data_ov002_0210c398;
extern struct OamAttr data_ov002_0210c3a0;
extern struct OamAttr data_ov002_0210c3a8;
extern int IsButtonInputValid(void);
}
extern u8 NumStars(void);
extern int func_020138dc(void);

struct OamAttr;
#include "OAM.h"
#include "nitro/gx/gx_bgcnt.h"
#include "nitro/mi/memory.h"
#include "nitro/gx/g2.h"
#include "nitro/gx/gx.h"

/* gGameMode (CURRENT_GAMEMODE) is 2 while the fall-in-front-of-castle
 * cutscene runs: ContinueKuppaScriptIfNecessary stores 2 only when the
 * script it resumes is FALL_IN_FRONT_OF_CASTLE_CUTSCENE (sCutsceneEndingMarioFall),
 * and EndKuppaScript clears it once no script is left to resume. The
 * credits script does not set it. This int-returning predicate is what
 * makes the ROM materialize 0/1 before testing it. */
static inline int IsCastleFallCutsceneRunning(void) {
    return gGameMode == 2;
}

void Message::EndTalk() {
    /* Restore music to 0x7f. Slower ramp than PrepareTalk. */
    Sound::ChangeMusicVolume(0x7f, 0x000064cc);
    data_0209d664 = 0;
}

void Message::PrepareTalk() {
    /* Duck the music to 0x40 before dialogue. EndTalk is the inverse. */
    Sound::ChangeMusicVolume(0x40, 0x0000c999);
    data_0209d664 = 1;
}

/* Text code 2: marks an answer choice. Arg 0 sets the cursor row; 1..3 record
   the choice position and set the choice mode Update then drives. */
void Message::AddChoice() {

    struct S {
        u8 b[8];
    };
    struct S *p = (struct S *)gCurrentMsgText;
    u16 v = p->b[4] | (p->b[3] << 8);
    u8 idx;
    switch (v) {
    case 0:
        gMsgChoiceLine = data_0209d6b4;
        break;
    case 1:
        idx = gMsgChoiceIndex;
        gMsgChoiceIndex = idx + 1;
        gMsgChoicePositions[idx] = gMsgLineWidth;
        AddChar(0x4d);
        data_0209d694 = 1;
        break;
    case 2:
        idx = gMsgChoiceIndex;
        gMsgChoiceIndex = idx + 1;
        gMsgChoicePositions[idx] = data_0209d6b4;
        AddChar(0x4d);
        data_0209d694 = 2;
        break;
    case 3:
        idx = gMsgChoiceIndex;
        gMsgChoiceIndex = idx + 1;
        gMsgChoicePositions[idx] = data_0209d6b4;
        AddChar(0x4d);
        data_0209d694 = 3;
        break;
    }
}

void Message::AddNumber(void) {

    struct MsgTextChar {
        u8 unk0;
        u8 unk1;
        u8 unk2;
        u8 indexHi; /* 3 */
        u8 indexLo; /* 4 */
        u8 mode;    /* 5 */
        u8 base;    /* 6 */
    };

    struct MsgTextChar *state = (struct MsgTextChar *)gCurrentMsgText;
    u16 idx = state->indexLo | (state->indexHi << 8);
    switch (idx) {
    case 0: {
        u8 mode = state->mode;
        u8 num = 0;
        int leading = 0;
        u8 base = state->base;
        int i;
        switch (mode) {
        case 0:
            num = base - NumStars();
            break;
        case 1:
            num = func_020138dc();
            break;
        case 2:
            num = base - SaveData::NumGlowingRabbitsFound();
            break;
        }
        for (i = 0; i < 3; i++) {
            int q = num / gPowersOfTen[i];
            if (q != 0 || leading != 0 || i == 2) {
                Message::AddChar(gDigitGlyphs[q]);
                leading = 1;
            }
            num = num % gPowersOfTen[i];
        }
        break;
    }
    case 1:
        break;
    }
}

void Message::AddCharPair() {
    /* Text code 3. Calls AddChar twice with the font byte and the next byte.
       Index is gCurrentMsgText bytes [3] and [4], looked up in data_0208ee6c. */

    struct MsgTextChar {
        u8 unk0;
        u8 unk1;
        u8 unk2;
        u8 indexHi; /* offset 3 */
        u8 indexLo; /* offset 4 */
    };
    struct MsgTextChar *state = (struct MsgTextChar *)gCurrentMsgText;
    u16 idx = state->indexLo | (state->indexHi << 8);
    AddChar(data_0208ee6c[idx]);
    AddChar((data_0208ee6c[idx] + 1) & 0xff);
}

void Message::ScrollText(void) {
    int n;
    int i;
    int j;
    u32 *p;

    if (data_0209d698 != 0) {
        p = (u32 *)((u32)G2S_GetBG1CharPtr() + 0x4000);
    } else {
        p = (u32 *)((int)G2_GetBG3CharPtr() + 0x4000);
    }

    for (i = 0; i < gCurrentMsgEntry[6] * 2; i++) {
        for (j = 0; j < data_0209d6a8; j++) {
            MI_CpuCopy32(p + 4, p, 0x10);
            if (i == gCurrentMsgEntry[6] * 2 - 1) {
                p[4] = 0;
                p[5] = 0;
                p[6] = 0;
                p[7] = 0;
            } else {
                MI_CpuCopy32(p + data_0209d6a8 * 8, p + 4, 0x10);
            }
            p += 8;
        }
    }

    n = gCurrentMsgEntry[6] * 2;
    if (data_0209d698 != 0) {
        p = (u32 *)((u32)G2S_GetBG1CharPtr() + ((data_0209d6a8 * (n - 1) + 0x200) << 5) + 0x10);
    } else {
        p = (u32 *)((int)G2_GetBG3CharPtr() + ((data_0209d6a8 * (n - 1) + 0x200) << 5) + 0x10);
    }

    {
        int cnt = gMsgLineGlyphCount;
        int k;
        u8 pos = gMsgLineOffsetX;

        k = 0;
        if (cnt > 0) {
            int base = data_0209d6a0;
            u8 *widths = data_0209d710;

            do {
                u8 bit = pos & 7;
                int word = (u32)pos >> 3;
                u32 *q = &p[word << 3];
                int *mask = &data_0208eeac[bit];

                p[word << 3] |= *mask & ((u32 *)data_0209d74c)[base];
                q[1] |= *mask & ((u32 *)data_0209d74c)[base + 1];
                q[2] |= *mask & ((u32 *)data_0209d74c)[base + 2];
                q[3] |= *mask & ((u32 *)data_0209d74c)[base + 3];

                if (bit != 0) {
                    int *omask = &data_0208ee8c[bit];

                    q[8] = ((u32 *)data_0209d74c)[base] & *omask;
                    q[9] = ((u32 *)data_0209d74c)[base + 1] & *omask;
                    q[10] = ((u32 *)data_0209d74c)[base + 2] & *omask;
                    q[11] = ((u32 *)data_0209d74c)[base + 3] & *omask;
                }

                pos = (u8)(pos + *widths);
                base += 0x10;
                widths++;
                k++;
            } while (k < cnt);
        }
    }

    data_0209d6a0 += 3;
}

/* DrawGlyphRun: walks the message bytes at gCurrentMsgText (0xfd and 0xff end the run, 0xfe
 * skips a record) and blits each character's 8x16 tiles into BG2 (mode 1) or sub BG0 (mode
 * 0) char memory, shifting by the pixel column when it is not tile-aligned and advancing
 * by the glyph width table data_0208f174; callers are both halves of DrawCenteredLines
 */
void Message::DrawGlyphRun(int mode) {
    int base;
    int opcode;
    unsigned int acc;
    int size;
    int startRow;
    int r4addr;
    unsigned char *cursor;
    acc = gMsgLineOffsetX;
    base = (int)G2_GetBG3CharPtr() + 0x8000;
    startRow = 0;
    size = 0x40;
    for (;;) {
        cursor = gCurrentMsgText;
        opcode = *cursor;
        switch (opcode) {
        case 0xfd:
            return;
        case 0xfe:
            gCurrentMsgText = cursor + cursor[1];
            continue;
        case 0xff:
            return;
        }
        if (mode != 0) {
            r4addr = (int)G2_GetBG2CharPtr() + (((data_0209d674 + 0x280) + (acc >> 3)) << 5);
        } else {
            r4addr = (u32)G2S_GetBG0CharPtr() + (((data_0209d6a8 + 0x200) + (acc >> 3)) << 5);
        }
        if ((acc & 0xf) == 0) {
            int lo2 = opcode & 0xf;
            int hi2 = opcode & 0xf0;
            int w;
            MI_CpuCopy32((void *)(base + (((lo2 << 1) + (hi2 << 2)) << 5)), (void *)r4addr, size);
            w = (gMsgLineWidth + 7) / 8;
            MI_CpuCopy32((void *)(base + ((lo2 + ((hi2 << 1) + 0x10)) << 6)),
                         (void *)(r4addr + (w << 5)), size);
        } else {
            int lo;
            int hi;
            int r8addr;
            int sh;
            int r7addr;
            int i;
            int row;
            short rem;
            short val;
            int w8;
            int inv;
            int lshift;
            int rshift;
            lo = opcode & 0xf;
            hi = opcode & 0xf0;
            r8addr = base + (((lo << 1) + (hi << 2)) << 5);
            sh = acc & 7;
            val = (short)(int)data_0208f174[opcode];
            row = startRow;
            w8 = ((gMsgLineWidth + 7) / 8) << 3;
            r7addr = r8addr + 0x20;
            lshift = sh << 2;
            inv = 8 - sh;
            rshift = inv << 2;
            for (; row < 16; row++) {
                i = (row >> 3) * w8 + (row & 7);
                ((int *)r4addr)[i] |= *(int *)r8addr << lshift;
                rem = val;
                rem -= inv;
                if (rem > 0) {
                    (((int *)r4addr) + i)[8] =
                        (*(unsigned int *)r8addr >> rshift) | (*(int *)r7addr << lshift);
                    rem = rem - 8;
                }
                if (rem > 0)
                    *(int *)((char *)r4addr + (i << 2) + 0x40) = *(unsigned int *)r7addr >> rshift;
                r8addr += 4;
                r7addr += 4;
                if (row == 7) {
                    r8addr += 0x3e0;
                    r7addr += 0x3e0;
                }
            }
        }
        acc = (acc + data_0208f174[opcode]) & 0xff;
        gCurrentMsgText = gCurrentMsgText + 1;
    }
}

#pragma push
/* opt_common_subs stays off: the inner loop reads data_0209d74c[j + i * 16] once
 * per store the way the cartridge does, and CSE shares the two loads
 * (0x218 against 0x220). */
/* Kept (#821 r79): a glyph-word pointer local, the commuted index i * 16 + j, mask pointer
   locals, and inline GlyphWord/LeftMask/RightMask accessors are 0x218 to 0x224 against 0x220. */
#pragma opt_common_subs off
void Message::DrawLine(int a0) {
    int start;
    int *sl;
    int j;
    u32 sb;
    int i;
    int off;
    u8 n;
    int step;

    if (data_0209d668 != 0) {
        sl = (int *)((u32)G2S_GetBG0CharPtr() + ((data_0209d6c0 * data_0209d6a8 * 2 + 0x200) << 5));
    } else if (data_0209d690 != 0) {
        sl = (int *)((u32)G2S_GetBG0CharPtr() + (data_0209d6e0 << 5));
    } else if (data_0209d698 == 2) {
        sl = (int *)(((char *)G2_GetBG1CharPtr()) +
                     ((data_0209d6c0 * data_0209d6a8 * 2 + 0x200) << 5));
    } else if (data_0209d698 == 1) {
        sl = (int *)(((char *)G2S_GetBG1CharPtr()) +
                     ((data_0209d6c0 * data_0209d6a8 * 2 + 0x200) << 5));
    } else {
        sl = (int *)(((char *)G2_GetBG3CharPtr()) +
                     ((data_0209d6c0 * data_0209d6a8 * 2 + 0x200) << 5));
    }

    start = gMsgLineOffsetX;
    n = gMsgLineGlyphCount;
    step = (a0 - 1) << 5;

    sb = (u32)(((long long)(int)start));
    for (j = 0; j < 16; j++) {
        for (i = 0; i < n; i++) {
            int blk = sb >> 3;
            u8 col = sb & 7;
            int row = blk * 8;
            sl[row] = sl[row] | (data_0208eeac[col] & data_0209d74c[j + i * 16]);
            if (col != 0) {
                (sl + row)[8] = data_0208ee8c[col] & data_0209d74c[j + i * 16];
            }
            sb = (sb + data_0209d710[i]) & 0xff;
        }
        sl++;
        if (j == 7) {
            sl = (int *)(((char *)sl) + step);
        }
        sb = start;
    }

    data_0209d6c0 = data_0209d6c0 + 1;
}
#pragma pop

void Message::AddChar(u8 c) {
    int i;
    int *ip;
    unsigned int word;
    unsigned int masked;
    int mask;
    int sh;

    if (data_0209d698 == 2)
        ip = (int *)((char *)data_0209d6f8 + (((c & 0x1f) + ((c & 0xe0) << 1)) << 5));
    else if (data_0209d698 == 1)
        ip = (int *)((char *)G2S_GetBG1CharPtr() + (((c & 0x1f) + ((c & 0xe0) << 1)) << 5));
    else
        ip = (int *)((char *)G2_GetBG3CharPtr() + (((c & 0x1f) + ((c & 0xe0) << 1)) << 5));

    mask = data_0208eecc[gMsgBoxStyle];
    sh = gMsgGlyphShift;
    for (i = 0; i < 16; i++) {
        word = *ip++;
        masked = word & mask;
        if (sh != 0) {
            masked = (masked >> ((8 - sh) << 2)) | (masked << (sh << 2));
            data_0209d74c[data_0209d704] = masked;
        } else {
            data_0209d74c[data_0209d704] = masked;
        }
        if (i == 7)
            ip += 0xf8;
        data_0209d704 = data_0209d704 + 1;
    }

    {
        unsigned char width = data_0208f074[c];
        int b = gMsgLineWidth;
        int d = gMsgGlyphShift;
        gMsgGlyphShift = (d + width) & 7;
        data_0209d710[gMsgLineGlyphCount] = width;
        gMsgLineWidth = b + width;
        gMsgLineGlyphCount = gMsgLineGlyphCount + 1;
    }
}

void Message::MeasureLine(int mode) {
    int i;
    u8 *p = gCurrentMsgText;
    gMsgLineGlyphCount = 0;
    gMsgLineWidth = 0;
    i = 0;
    for (;;) {
        u8 v = p[i];
        i++;
        switch (v) {
        case 0xff:
            data_0209d6bc = 8;
            return;
        case 0xfd:
            data_0209d6bc = 2;
            return;
        case 0xfe:
            break;
        default:
            if (mode == 0)
                gMsgLineWidth = gMsgLineWidth + data_0208f074[v];
            else
                gMsgLineWidth = gMsgLineWidth + data_0208f174[v];
            gMsgLineGlyphCount = gMsgLineGlyphCount + 1;
            break;
        }
    }
}

/* Lays out the next text line: glyphs until 0xfd (line end) or 0xff (message
   end), 0xfe runs a text code. Then picks the next Update state. */
void Message::LayoutLine() {
    int added = 0;

    gMsgGlyphShift = gMsgLineOffsetX & 7;
    if (data_0209d6b8 == 0) {
        data_0209d704 = 0;
        gMsgLineGlyphCount = 0;
        gMsgLineWidth = 0;
        MI_CpuClear32(data_0209d74c, 0xf00);
    }

    while (1) {
        u8 *cur;
        u8 c;
        cur = gCurrentMsgText;
        c = *cur;
        switch (c) {
        case 0xff:
            if (added != 0) {
                if (data_0209d69c == 0) {
                    data_0209d6bc = 2;
                } else {
                    data_0209d6bc = 3;
                    data_0209d6a0 = 0;
                }
                data_0209d6b4 = data_0209d6b4 + 1;
            } else {
                if (data_0209d69c != 0) {
                    u8 *p = gCurrentMsgEntry;
                    u8 v = data_0209d6b4;
                    if (v < p[6]) {
                        data_0209d6b4 = v + 1;
                        data_0209d6a0 = 0;
                        data_0209d6bc = 3;
                    } else {
                        u8 m = data_0209d694;
                        if (m == 1) {
                            data_0209d6bc = 4;
                            gMsgChoiceIndex = 0;
                        } else if (m == 2) {
                            data_0209d6bc = 6;
                            gMsgChoiceIndex = 0;
                        } else if (m == 3) {
                            data_0209d6bc = 5;
                            gMsgChoiceIndex = 0;
                        } else {
                            data_0209d6bc = 8;
                        }
                    }
                } else {
                    u8 m = data_0209d694;
                    if (m == 1) {
                        data_0209d6bc = 4;
                        gMsgChoiceIndex = 0;
                    } else if (m == 2) {
                        data_0209d6bc = 6;
                        gMsgChoiceIndex = 0;
                    } else if (m == 3) {
                        data_0209d6bc = 5;
                        gMsgChoiceIndex = 0;
                    } else {
                        data_0209d6bc = 8;
                    }
                }
            }
            return;

        case 0xfe: {
            u8 idx = cur[2];
            data_0209d700 = idx;
            (MSG_GEN_TEXT_FUNCS + idx)[-1]();
            gCurrentMsgText = gCurrentMsgText + gCurrentMsgText[1];
            continue;
        }

        case 0xfd:
            if (data_0209d69c != 0) {
                u8 *p = gCurrentMsgEntry;
                u8 v = data_0209d6b4;
                if (v != p[6]) {
                    data_0209d6b4 = v + 1;
                    data_0209d6bc = 3;
                    data_0209d6a0 = 0;
                    if (data_0209d6b4 != p[6]) {
                        gCurrentMsgText = cur + 1;
                    }
                    return;
                }
                data_0209d6bc = 7;
                return;
            } else {
                u8 *p = gCurrentMsgEntry;
                u8 v = data_0209d6b4;
                if (v != p[6]) {
                    data_0209d6b4 = v + 1;
                    if (data_0209d6b4 != p[6]) {
                        gCurrentMsgText = cur + 1;
                    }
                    data_0209d6bc = 2;
                    return;
                }
                data_0209d6bc = 7;
                return;
            }

        default:
            AddChar(c);
            added = 1;
            gCurrentMsgText = gCurrentMsgText + 1;
        }
    }
}

int Message::UpdateWindow() {
    if (gIsMessageDisappearing == 0) {
        if (gMsgBoxWinLeft > gMsgBoxLeft || gMsgBoxWinTop > gMsgBoxTop) {
            int t;
            s16 v;
            int mask;

            gMsgBoxOpenStep++;
            t = gMsgBoxOpenStep * (gMsgBoxCenterX - gMsgBoxLeft + 1);
            t = gMsgBoxCenterX - t / 8;
            v = t;
            if (v < 0)
                gMsgBoxWinLeft = 0;
            else
                gMsgBoxWinLeft = t;
            t = gMsgBoxOpenStep * (gMsgBoxCenterY - gMsgBoxTop + 1);
            gMsgBoxWinTop = gMsgBoxCenterY - t / 8;
            mask = 0;
            if (gMsgBoxWinLeft <= gMsgBoxLeft) {
                gMsgBoxWinLeft = gMsgBoxLeft;
                mask = 1;
            }
            if (gMsgBoxWinTop <= gMsgBoxTop) {
                mask |= 2;
                gMsgBoxWinTop = gMsgBoxTop;
            }
            if (mask == 3)
                data_0209d6bc = data_0209d6ac;

            if (data_0209d698 != 0) {
                G2S_SetWnd0Position(gMsgBoxWinLeft, gMsgBoxWinTop,
                                    gMsgBoxCenterX * 2 - gMsgBoxWinLeft + 1,
                                    gMsgBoxCenterY * 2 - gMsgBoxWinTop + 1);
            } else {
                G2_SetWnd0Position(gMsgBoxWinLeft, gMsgBoxWinTop,
                                   gMsgBoxCenterX * 2 - gMsgBoxWinLeft + 1,
                                   gMsgBoxCenterY * 2 - gMsgBoxWinTop + 1);
            }
            return 0;
        }
        return 1;
    }

    if (gMsgBoxWinLeft < gMsgBoxCenterX && gMsgBoxWinTop < gMsgBoxCenterY) {
        int t;
        int t2;

        gMsgBoxOpenStep--;
        t = gMsgBoxOpenStep * (gMsgBoxCenterX - gMsgBoxLeft + 1);
        t2 = gMsgBoxOpenStep * (gMsgBoxCenterY - gMsgBoxTop + 1);
        gMsgBoxWinLeft = gMsgBoxCenterX - t / 8;
        gMsgBoxWinTop = gMsgBoxCenterY - t2 / 8;
        gMsgBoxWinLeft += 7;
        gMsgBoxWinTop += 5;
        if (gMsgBoxWinLeft >= gMsgBoxCenterX)
            gMsgBoxWinLeft = gMsgBoxCenterX;
        if (gMsgBoxWinTop >= gMsgBoxCenterY)
            gMsgBoxWinTop = gMsgBoxCenterY;

        if (data_0209d698 != 0) {
            G2S_SetWnd0Position(gMsgBoxWinLeft, gMsgBoxWinTop,
                                gMsgBoxCenterX * 2 - gMsgBoxWinLeft + 1,
                                gMsgBoxCenterY * 2 - gMsgBoxWinTop + 1);
        } else {
            G2_SetWnd0Position(gMsgBoxWinLeft, gMsgBoxWinTop,
                               gMsgBoxCenterX * 2 - gMsgBoxWinLeft + 1,
                               gMsgBoxCenterY * 2 - gMsgBoxWinTop + 1);
        }
        return 0;
    }

    gNextActorUpdateMask &= ~0x80000000;
    if (ShouldLowerMusic() != 0) {
        Sound::ChangeMusicVolume(0x7f, 0x000064cc);
    }
    data_0209d660 = 0;
    gIsMessageDisappearing = 0;
    if (data_0209d698 != 0) {
        gSubScreenLayers &= ~2;
        GXS_SetVisiblePlane(gSubScreenLayers);
        G2S_BlendNone();
        G2S_SetWnd0InsidePlane(GX_WND_PLANEMASK_NONE, 0);
        G2S_SetWndOutsidePlane(GX_WND_PLANEMASK_NONE, 0);
        GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    } else {
        gMainScreenLayers &= ~DISPLAY_LAYER_BG3;
        GX_SetVisiblePlane(gMainScreenLayers);
        G2_BlendNone();
        G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_NONE, 0);
        G2_SetWndOutsidePlane(GX_WND_PLANEMASK_NONE, 0);
        GX_SetVisibleWnd(GX_WNDMASK_NONE);
    }
    return 0;
}

void Message::Update() {
    switch (data_0209d6bc) {
    case 1: {
        if (!IsCastleFallCutsceneRunning()) {
            gMsgLineOffsetX = 0;
        } else {
            MeasureLine(0);
            gMsgLineOffsetX =
                (u8)((((MessageEntry *)gCurrentMsgEntry)->width - gMsgLineWidth) >> 1);
        }
        LayoutLine();
        return;
    }
    case 2: {
        DrawLine(data_0209d6a8);
        data_0209d6bc = 1;
        return;
    }
    case 3: {
        gMsgLineOffsetX = 0;
        ScrollText();
        data_0209d6a0 += 1;
        if (data_0209d6a0 != 16) {
            return;
        }
        data_0209d6bc = 1;
        gMsgLineOffsetX = 0;
        LayoutLine();
        return;
    }
    case 4: {
        s16 t;
        if (IsButtonInputValid() != 0) {
            gMessageResult = gMsgChoiceIndex + 1;
            gIsMessageDisappearing = 1;
            return;
        }
        t = data_0209f498[gActivePlayerSlot].nx;
        if (t > 0x80) {
            if (gMsgChoiceIndex == 0) {
                func_02012790(0x96);
            }
            gMsgChoiceIndex = 1;
        } else if (t < -0x80) {
            if (gMsgChoiceIndex != 0) {
                func_02012790(0x96);
            }
            gMsgChoiceIndex = 0;
        } else if (gSaveBlock.file.controllerMode == 0 &&
                   (*(u16 *)((u8 *)data_020a0e5a + gActivePlayerSlot * 4) & 0x30)) {
            gMsgChoiceIndex ^= 1;
            func_02012790(0x96);
        }
        {
            int r5 = gMsgChoicePositions[gMsgChoiceIndex] + gMsgBoxLeft + 12;
            int r4 = gMsgBoxTop + (gMsgChoiceLine * 16) + 14;
            if (gGlobalTimer & (0x10 / gFrameStep)) {
                OAM::Render(0, &data_ov002_0210c3a8, r5, r4, -1, -1, 0x1000, 0x1000, 0, -1);
            } else {
                OAM::Render(0, &data_ov002_0210c3a0, r5, r4, -1, -1, 0x1000, 0x1000, 0, -1);
            }
            return;
        }
    }
    case 5: {
        s16 t;
        if (IsButtonInputValid() != 0) {
            gMessageResult = gMsgChoiceIndex + 1;
            gIsMessageDisappearing = 1;
            return;
        }
        t = data_0209f498[gActivePlayerSlot].ny;
        if (t > 0x80) {
            if (gMsgChoiceIndex == 0) {
                func_02012790(0x96);
            }
            gMsgChoiceIndex = 1;
        } else if (t < -0x80) {
            if (gMsgChoiceIndex != 0) {
                func_02012790(0x96);
            }
            gMsgChoiceIndex = 0;
        } else if (gSaveBlock.file.controllerMode == 0 &&
                   (*(u16 *)((u8 *)data_020a0e5a + gActivePlayerSlot * 4) & 0xC0)) {
            gMsgChoiceIndex ^= 1;
            func_02012790(0x96);
        }
        {
            int r5 = gMsgBoxLeft + 12;
            int r4 = gMsgBoxTop + (gMsgChoicePositions[gMsgChoiceIndex] * 16) + 14;
            if (gGlobalTimer & (0x10 / gFrameStep)) {
                OAM::Render(0, &data_ov002_0210c3a8, r5, r4, -1, -1, 0x1000, 0x1000, 0, -1);
            } else {
                OAM::Render(0, &data_ov002_0210c3a0, r5, r4, -1, -1, 0x1000, 0x1000, 0, -1);
            }
            return;
        }
    }
    case 6: {
        int touchBegan;
        int idx;
        u8 f0;
        if (IsButtonInputValid() != 0) {
            gMessageResult = gMsgChoiceIndex + 1;
            gIsMessageDisappearing = 1;
            return;
        }
        idx = gActivePlayerSlot;
        /* Stylus down with the edge bit set: the touch began this frame.
           The ROM keeps this 0/1 in a register; an inline predicate folds
           it away. */
        touchBegan = 0;
        f0 = gTouchInfo[idx].held;
        if (f0 != 0 && gTouchInfo[idx].edge != 0)
            touchBegan = 1;
        if (touchBegan != 0) {
            data_0209d6d8 = gTouchInfo[idx].y;
            data_0209d6d8 -= (s16)(gMsgChoiceIndex * 8);
        } else if (f0 != 0) {
            s16 debval = gTouchInfo[idx].y;
            data_0209d6dc = debval - data_0209d6d8;
            if (data_0209d6dc > 16) {
                data_0209d6dc = 16;
                data_0209d6d8 = debval - 16;
            } else if (data_0209d6dc < 0) {
                data_0209d6dc = 0;
                data_0209d6d8 = debval;
            }
            switch (gMsgChoiceIndex) {
            case 0:
                if (data_0209d6dc > 0 && data_0209d6dc >= 8) {
                    gMsgChoiceIndex += 1;
                    func_02012790(0x96);
                }
                break;
            case 1:
                if (data_0209d6dc > 0) {
                    if (data_0209d6dc >= 16) {
                        gMsgChoiceIndex += 1;
                        func_02012790(0x96);
                    } else if (data_0209d6dc <= 6) {
                        gMsgChoiceIndex -= 1;
                        func_02012790(0x96);
                    }
                }
                break;
            case 2:
                if (data_0209d6dc > 0 && data_0209d6dc <= 14) {
                    gMsgChoiceIndex -= 1;
                    func_02012790(0x96);
                }
                break;
            }
        } else if (gSaveBlock.file.controllerMode == 0) {
            u16 mask = data_020a0e5a[idx * 2];
            if (mask & 0xC0) {
                u8 target = (mask & 0x40) ? 0 : 2;
                if (gMsgChoiceIndex != target) {
                    if (target != 0) {
                        gMsgChoiceIndex += 1;
                    } else {
                        gMsgChoiceIndex -= 1;
                    }
                    func_02012790(0x96);
                }
            }
        }
        {
            int r5 = gMsgBoxLeft + 12;
            int r4 = gMsgBoxTop + (gMsgChoicePositions[gMsgChoiceIndex] * 16) + 14;
            if (gGlobalTimer & (0x10 / gFrameStep)) {
                OAM::Render(0, &data_ov002_0210c3a8, r5, r4, -1, -1, 0x1000, 0x1000, 0, -1);
            } else {
                OAM::Render(0, &data_ov002_0210c3a0, r5, r4, -1, -1, 0x1000, 0x1000, 0, -1);
            }
            return;
        }
    }
    case 7: {
        if (((gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) && !IsCastleFallCutsceneRunning() &&
             IsButtonInputValid() != 0) ||
            gMsgAdvanceRequested != 0) {
            gCurrentMsgText += 1;
            data_0209d69c = 1;
            data_0209d6b4 = 0;
            gMsgAdvanceRequested = 0;
            data_0209d6bc = 1;
            func_02012790(0x14);
        }
        if (!(gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE)) {
            return;
        }
        {
            int r5 = ((gMsgBoxCenterX * 2) - 6) - gMsgBoxLeft;
            int r4 = ((gMsgBoxCenterY * 2) + 2) - gMsgBoxTop;
            if (!(gGlobalTimer & (0x10 / gFrameStep))) {
                return;
            }
            if (gMsgBoxStyle != 0) {
                OAM::Render(0, &data_ov002_0210c390, r5, r4, -1, -1, 0x1000, 0x1000, 0, -1);
            } else {
                OAM::Render(0, &data_ov002_0210c398, r5, r4, -1, -1, 0x1000, 0x1000, 0, -1);
            }
            return;
        }
    }
    case 8: {
        if (((gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) && !IsCastleFallCutsceneRunning() &&
             IsButtonInputValid() != 0) ||
            gMsgAdvanceRequested != 0) {
            gIsMessageDisappearing = 1;
            gMsgAdvanceRequested = 0;
            data_0209d6bc = 9;
            if (IsCastleFallCutsceneRunning()) {
                return;
            }
            if (gMsgBoxStyle != 0) {
                func_02012790(0x21);
                return;
            }
            func_02012790(5);
        }
        return;
    }
    }
}
