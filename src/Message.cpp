//cpp
/* Message window. The display entry points and the helpers that draw one
 * line into a background.
 *
 * leftovers:
 * - defer_codegen is off so this file emits in source order. The per-function
 *   optimization pragmas are brackets; under deferred codegen they would be
 *   last-wins for the whole file.
 * - Display is the only Message method here that takes this. The others are
 *   static and drive the globals around data_0209d660.
 * - gMessageEntries is the bank's MessageEntry array (MessageBank.h). Where
 *   indexing it by a runtime index swaps the base and index registers, the
 *   entry is addressed as (char *)gMessageEntries + idx * 8 and read through
 *   a MessageEntry cast.
 *   gCurrentMsgEntry stays u8 * (Message2.cpp spells it so) and is read
 *   back through a MessageEntry cast.
 * - gCurrentMsgText is int here; Message2.cpp reads the same word as u8 *.
 *   The course-name lines set the cursor and then step it past three
 *   leading bytes with `+= 3`, and both stores emit.
 * - IsStarCollected and Message::DisplayText stay local externs. The header
 *   spellings take s8 / u16 and those parameters emit a narrow the ROM does
 *   not have. DisplayText must see this untruncated.
 * - BG pointer getters are the SDK's G2_ / G2S_ functions
 *   (nitro/gx/gx_bgcnt.h). They return void *, so each call site casts
 *   to the type it computes with.
 * - The ROM has no English name for these helpers. The named ones are
 *   read off their bodies and callers; the func_ ones have no evidence yet.
 * - Message::SetTextGlobals opens the file: it is first by address
 *   (0x0201cb2c). dScStage_c::UpdateMessage, the stage's per-frame message
 *   driver, follows it.
 */

#pragma defer_codegen off
#include "types.h"
#include "nitro/hw/registers.h"
#include "Message.h"
#include "nitro/gx/g2.h"
#include "SaveData.h"
#include "dScStage_c.h"
#include "Sound.h"
#include "MessageBank.h"
#include "nitro/gx/gx_bgcnt.h"
#include "nitro/gx/gx_load.h"
#include "nitro/mi/memory.h"
#include "nitro/gx/gx.h"

extern u8 gMainScreenLayers;
extern u8 gSubScreenLayers;
/* The message system's .bss, 0x0209d64c..0x0209e64c, defined here. mwcc
   sorts a translation unit's .bss objects by ascending size, and this run
   climbs without a drop from the u8 state through the 16-bit words, the
   choice table, the words and pointers, to the two glyph buffers. Its
   readers are this file and Message2.cpp: the two tree files that tile
   .text 0x0201ab04..0x0201fec8, with this file carrying
   Message::SetTextGlobals, LoadFont and Message::LoadText as one original
   translation unit. Every object below is reached from more than one of
   them or from outside the run, so all stay global. The address-named
   objects keep their address names. */
/* The message box rectangle, set when a box opens (Message.cpp's layout code):
   gMsgBoxLeft/gMsgBoxTop are its final left and top edges and
   gMsgBoxCenterX/gMsgBoxCenterY its centre. The window registers (WIN0H/WIN0V)
   are written as (edge << 8) | (2 * centre - edge + 1), so the right and bottom
   edges mirror the left and top. gMsgBoxWinLeft/gMsgBoxWinTop are the edges
   the window is drawn with right now: they start at the centre and the
   opening animation walks them out to gMsgBoxLeft/gMsgBoxTop. At runtime the
   next-page arrow sits at (2 * centre x - 6 - left, 2 * centre y + 2 - top),
   by the box's bottom-right corner. */
u8 gMsgBoxWinTop;
u8 gMsgBoxLeft;
u8 gIsSavingMessageDisplayed;
u8 gMsgBoxWinLeft;
u8 gMsgLineOffsetX;
u8 data_0209d660;
u8 data_0209d664;
u8 data_0209d668;
u8 gMsgAdvanceRequested;
u8 gIsMessageDisappearing;
u8 data_0209d674;
u8 gMsgGlyphShift;
u8 gSaveMessageTimer;
u8 gMsgBoxOpenStep;
u8 gMessageResult;
/* The line a horizontal (mode 1) choice sits on (Message2.cpp). */
u8 gMsgChoiceLine;
u8 gMsgChoiceIndex;
u8 data_0209d690;
u8 data_0209d694;
u8 data_0209d698;
u8 data_0209d69c;
u8 data_0209d6a0;
u8 gMsgLineGlyphCount;
u8 data_0209d6a8;
u8 data_0209d6ac;
u8 gMsgLineWidth;
u8 data_0209d6b4;
u8 data_0209d6b8;
u8 data_0209d6bc;
u8 data_0209d6c0;
/* The message box's style: the text colour mask (data_0208eecc[it]), which
   next-page arrow sprite is drawn, and the closing sound (0x21 or 5). The
   Display* entry points set it: 1 for a sign (black arrow), 0 for a character
   talking (white arrow). Under melonDS, flipping it on an open sign box turns
   the arrow white, and on a Toad's box turns it black. */
u8 gMsgBoxStyle;
u8 gMsgBoxCenterY;
u8 gMsgBoxTop;
u8 gMsgBoxCenterX;
s16 gCurrentMsgId;
s16 data_0209d6d8;
s16 data_0209d6dc;
u16 data_0209d6e0;
/* Where each choice's cursor goes, recorded by AddChoice (Message2.cpp). The
   bound is the 4-byte slot the object occupies. */
u8 gMsgChoicePositions[4];
/* The message bank pointers Message::SetTextGlobals splits the loaded bank
   into (MessageBank.h describes the sections they point at). */
int gMessageBankHeader;
int gMessageDataSection;
u8 *gCurrentMsgEntry;
/* The text cursor. Message2.cpp reads it as u8 *. */
int gCurrentMsgText;
void *data_0209d6f8;
int gMessageBankBase;
int data_0209d700;
s32 data_0209d704;
MessageEntry *gMessageEntries;
MessageInfoSection *gMessageInfoSection;
u8 data_0209d710[0x3c];
s32 data_0209d74c[0x3c0];
extern u8 gDigitGlyphs[];
extern u8 data_0208f074[];
extern u8 gLevelClearActive;
extern u8 gCurrentStarId;
extern u8 gCollectedStarId;
extern u8 gGameMode;
extern s32 gRunningKuppaScript;
extern s8 gNextSublevel;
extern u32 gNextActorUpdateMask;
extern s32 gFrameStep;
extern "C" {

extern void SetBg1Offset(int a, int b);
extern void SetBg3Offset(int a, int b);
extern void SetSubBg1Offset(int a, int b);
}

extern int IsStarCollected(s32 a, s32 b);
extern "C" int SublevelToLevel(int a);
extern "C" {
extern int GetOwnerLanguage(void);
extern void *LoadFile(int handle);
extern void *Mg_GetWorkBuffer(void);
extern int LoadFileAt(int handle, void *dest);
extern void Deallocate(void *ptr);
extern void DecompressLZ16(void *src, void *dst);
}

namespace Sound {
int ChangeMusicVolume(u32 a, s32 b);
}

void LoadControllerModeText(int param0);
void Message_DrawLineBG2(void);
extern "C" void Message_DrawCenteredLine(int mapPos, int width);

/* Splits the loaded message bank into the pointers the renderer reads; the
   layout it pins is spelled out in MessageBank.h. The VS build's twin is
   Message::SetTextGlobalsVS (word-identical with relocations masked). */
void Message::SetTextGlobals() {
    int bankBase = gMessageBankBase;
    int infoSection = bankBase + 0x20;
    gMessageBankHeader = bankBase;
    gMessageInfoSection = (MessageInfoSection *)infoSection;
    int dataSection = infoSection + ((MessageInfoSection *)infoSection)->sectionSize;
    gMessageDataSection = dataSection;
    gMessageEntries =
        (MessageEntry *)((u8 *)bankBase + sizeof(MessageBankHeader) + sizeof(MessageInfoSection));
}

void dScStage_c::UpdateMessage() {
    if (data_0209d660 == 0)
        return;

    if (Message::UpdateWindow()) {
        if (gIsSavingMessageDisplayed == 0) {
            Message::Update();
            return;
        }

        if (gCurrentMsgId == 0x295) {
            if (gSaveMessageTimer == 60) {
                SaveData::SaveCurrentFile();
            }
            if (gSaveMessageTimer != 0) {
                gSaveMessageTimer -= gFrameStep;
                if (gSaveMessageTimer == 0) {
                    gIsMessageDisappearing = 1;
                }
            }
            return;
        }

        if (gSaveMessageTimer != 0) {
            gSaveMessageTimer -= gFrameStep;
            if (gSaveMessageTimer == 0) {
                gIsMessageDisappearing = 1;
            }
        }
        return;
    }

    if (gIsSavingMessageDisplayed != 0) {
        if (data_0209d660 != 0)
            return;
        if (gCurrentMsgId != 0x295) {
            gIsSavingMessageDisplayed = 0;
            return;
        }
        Message::DisplaySaving(0x296);
    }
}

/* DisplayBootConfirmText: its only callers are dScBoot_c's confirm states (message 0x29a,
 * then 0x29b in STATE_OPEN_FINAL_CONFIRM); clears sub BG0 and draws the message centred
 */
void Message::DisplayBootConfirmText(int arg) {
    data_0209d660 = 0;
    ResetGlobals();
    data_0209d668 = 1;
    data_0209d6a8 = 0;
    MI_CpuClear32((u8 *)G2S_GetBG0CharPtr() + 0x4000, 0x2000);
    MI_CpuFill16(G2S_GetBG0ScrPtr(), 0x2ff, 0x800);
    gCurrentMsgId = arg;
    DrawCenteredLines(gCurrentMsgId == 0x29a ? 0x105 : 0xc5, 0xb0);
    gCurrentMsgId = 0x293;
    data_0209d6a8 = data_0209d6a8 << 1;
    Message_DrawCenteredLine(0x285, 0xa);
    gCurrentMsgId = gCurrentMsgId + 1;
    Message_DrawCenteredLine(0x291, 0xa);
}

void Message::DisplaySaveStatusText(unsigned short n)
{
    gCurrentMsgId = n;
    data_0209d660 = 0;
    ResetGlobals();
    data_0209d668 = 1;
    data_0209d6a8 = 0;
    data_0209d674 = 0;
    MI_CpuClear32((u8 *)G2S_GetBG0CharPtr() + 0x4000, 0x2000);
    MI_CpuFill16(G2S_GetBG0ScrPtr(), 0x2ff, 0x800);
    DrawCenteredLines(0x109, 0x70);
}

void Message::DisplayGameOverText(short a0) {
    gCurrentMsgId = a0;
    data_0209d660 = 0;
    ResetGlobals();
    data_0209d668 = 1;
    data_0209d6a8 = 0;
    data_0209d674 = 0;
    MI_CpuClear32((u8 *)G2S_GetBG0CharPtr() + 0x4000, 0x2000);
    MI_CpuFill16(G2S_GetBG0ScrPtr(), 0x2ff, 0x800);
    Message_DrawCenteredLine(0x100, 0x20);
    gCurrentMsgId = 0x27e;
    Message_DrawCenteredLine(0x1c0, 0x20);
}

void Message::DisplayLevelClearText(u16 msgID, u8 course) {
    DrawCourseTitle(course);
    gCurrentMsgId = msgID;
    data_0209d668 = 1;
    DisplayThreeLines(1);
}

/* DisplayCenteredMessage: sets gCurrentMsgId, resets the globals and calls
 * DrawCenteredLines(0xcf, 0x68); sole caller is DisplayOptionsMenuText
 */
void Message::DisplayCenteredMessage(int msgID) {
    gCurrentMsgId = msgID;
    data_0209d660 = 0;
    ResetGlobals();
    data_0209d668 = 1;
    data_0209d6a8 = 0;
    DrawCenteredLines(0xcf, 0x68);
}

void Message::DisplayOptionsMenuText(s16 n) {
    MI_CpuClear32((u8 *)G2S_GetBG0CharPtr() + 0x4000, 0x2000);
    MI_CpuFill16(G2S_GetBG0ScrPtr(), 0x2ff, 0x800);
    DisplayCenteredMessage(n);
    gCurrentMsgId = 0x287;
    data_0209d6c0 = 1;
    DrawCenteredLines(0x18f, 0x28);
    gCurrentMsgId = gCurrentMsgId + 1;
    DrawCenteredLines(0x197, 0x28);
    data_0209d6a8 = data_0209d6a8 << 1;
    gCurrentMsgId = 0x283;
    Message_DrawCenteredLine(0x280, 0x20);
}

/* n holds the line's width in pixels, a u8 like gMsgLineWidth it is read from. */
void LoadControllerModeText(int param0) {
    u8 n;
    int m, i;
    short *scr;

    gCurrentMsgId = param0;
    data_0209d660 = 0;
    Message::ResetGlobals();

    data_0209d668 = 1;
    data_0209d6a8 = 0;
    data_0209d674 = 0;
    Message_DrawLineBG2();

    n = gMsgLineWidth;
    m = (n + 7) / 8;
    scr = (short *)G2_GetBG2ScrPtr() + 0x20 + (16 - m / 2);
    i = 0;
    if (m > 0) {
        int v2 = m + 0x280;
        do {
            scr[i] = (i + 0x280);
            (scr + i)[0x20] = v2;
            v2++;
            i++;
        } while (i < m);
    }

    gCurrentMsgId++;
    Message_DrawLineBG2();
    n = gMsgLineWidth;
    m = (n + 7) / 8;
    scr = (short *)G2_GetBG2ScrPtr() + 0x420 + (16 - m / 2);
    i = 0;
    if (m > 0) {
        int mm = (n + 7) / 8;
        int d = data_0209d674;
        int v1 = d - mm * 2 + 0x280;
        int v2 = d - mm + 0x280;
        do {
            scr[i] = v1;
            (scr + i)[0x20] = v2;
            v1++;
            v2++;
            i++;
        } while (i < mm);
    }

    gCurrentMsgId++;
    Message_DrawLineBG2();
    n = gMsgLineWidth;
    m = (n + 7) / 8;
    scr = (short *)G2_GetBG2ScrPtr() + 0x820 + (16 - m / 2);
    i = 0;
    if (m > 0) {
        int mm = (n + 7) / 8;
        int d = data_0209d674;
        int v1 = d - mm * 2 + 0x280;
        int v2 = d - mm + 0x280;
        do {
            scr[i] = v1;
            (scr + i)[0x20] = v2;
            v1++;
            v2++;
            i++;
        } while (i < mm);
    }
}

void Message::DisplayControllerModeText(unsigned short n)
{
    gCurrentMsgId = n;
    data_0209d660 = 0;
    ResetGlobals();
    data_0209d668 = 1;
    data_0209d6a8 = 0;
    data_0209d674 = 0;
    MI_CpuClear32((u8 *)G2S_GetBG0CharPtr() + 0x4000, 0x2000);
    MI_CpuFill16(G2S_GetBG0ScrPtr(), 0x2ff, 0x800);
    DrawCenteredLines(0xa9, 0x70);
    gCurrentMsgId = gCurrentMsgId + 1;
    DrawCenteredLines(0x149, 0x70);
    gCurrentMsgId = gCurrentMsgId + 1;
    DrawCenteredLines(0x1e9, 0x70);
    data_0209d6a8 = data_0209d6a8 << 1;
    gCurrentMsgId = gCurrentMsgId + 1;
    Message_DrawCenteredLine(0x280, 0x20);
}

void Message::DrawCenteredLines(int p0, int p1) {
    int i;
    int idx = gCurrentMsgId;
    char *base = (char *)gMessageEntries;
    int n = (p1 >> 3) & 0xff;
    gCurrentMsgEntry = (u8 *)(base + idx * 8);
    gCurrentMsgText = gMessageBankBase + 0x28 + gMessageInfoSection->sectionSize +
                      ((MessageEntry *)(base + idx * 8))->textOffset;
    data_0209d6bc = 0;
    do {
        MeasureLine(0);
        gMsgLineOffsetX = (p1 - gMsgLineWidth) >> 1;
        {
            int cp = (u32)G2S_GetBG0CharPtr() + 0x4000;
            MI_CpuClear32((void *)(cp + (data_0209d6a8 << 6)), n << 6);
        }
        {
            short *scr = (short *)((u32)G2S_GetBG0ScrPtr() + p0 * 2);
            for (i = 0; i < n; i++) {
                scr[i] = (data_0209d6a8 << 1) + 0x200 + i;
                (scr + i)[0x20] = n + ((data_0209d6a8 << 1) + 0x200) + i;
            }
        }
        Message::LayoutLine();
        DrawLine(n);
        data_0209d6c0 = 1;
        data_0209d6a8 = data_0209d6a8 + n;
        p0 = (unsigned short)(p0 + 0x40);
    } while (data_0209d6bc != 8);
    data_0209d6bc = 0;
}

/* Lays out the current message line into the main BG2 tiles at
   data_0209d674 and advances it. The caller writes the screen map. */
void Message_DrawLineBG2(void) {
    int n;
    int idx = gCurrentMsgId;
    char *base = (char *)gMessageEntries;
    gCurrentMsgEntry = (u8 *)(base + idx * 8);
    gCurrentMsgText = gMessageBankBase + 0x28 + gMessageInfoSection->sectionSize +
                      ((MessageEntry *)(base + idx * 8))->textOffset;
    Message::MeasureLine(1);
    gMsgLineOffsetX = 0;
    n = ((gMsgLineWidth + 7) / 8) << 6;
    {
        int p = (int)G2_GetBG2CharPtr() + ((data_0209d674 + 0x280) << 5);
        MI_CpuClear32((void *)p, n);
    }
    Message::DrawGlyphRun(1);
    data_0209d674 = data_0209d674 + (u8)(((gMsgLineWidth + 7) / 8) << 1);
}

/* Lays out the current message line on the sub screen's BG0, centred in a
   field width tiles wide that starts at map entry mapPos. Whole tiles of
   the centring go into the map position; the remaining pixels go into
   gMsgLineOffsetX as a shift. The line takes the next character tiles after
   data_0209d6a8, two map rows per line. */
extern "C" void Message_DrawCenteredLine(int mapPos, int width) {
    int bytes;
    u8 *p;
    int i;
    int idx = gCurrentMsgId;
    char *base = (char *)gMessageEntries;
    u16 *map;
    int col;
    int old;

    gCurrentMsgEntry = (u8 *)(base + idx * 8);
    gCurrentMsgText = gMessageBankBase + 0x28 + gMessageInfoSection->sectionSize +
                      ((MessageEntry *)(base + idx * 8))->textOffset;
    Message::MeasureLine(1);
    old = gMsgLineWidth;
    gMsgLineOffsetX = ((width * 8 - old) & 0xf) >> 1;
    gMsgLineWidth = old + gMsgLineOffsetX;
    bytes = (gMsgLineWidth + 7) / 8 * 0x40;
    p = (u8 *)G2S_GetBG0CharPtr() + 0x4000 + (data_0209d6a8 << 5);
    col = width - (old + 7) / 8;
    MI_CpuClear32(p, bytes);
    map = (u16 *)G2S_GetBG0ScrPtr() + mapPos + (u16)(col >> 1);
    for (i = 0; i < (gMsgLineWidth + 7) / 8; i++) {
        map[i] = data_0209d6a8 + 0x200 + i;
        (&map[i])[0x20] = data_0209d6a8 + 0x200 + (gMsgLineWidth + 7) / 8 + i;
    }

    Message::DrawGlyphRun(0);
    data_0209d6a8 += (u8)((gMsgLineWidth + 7) / 8 * 2);
}

/* Lays out the pause and level-clear titles on BG3. Each line is rendered
   into the next run of character tiles from 0x200 (the 0x100 tiles cleared
   below; 0x2ff, the last, is the blank the map is filled with) and centred
   in the 32-column map, two tile rows per line, from row 4. Which lines
   appear depends on the course and on gLevelClearActive. A main course
   (course < 15) gets its number line, the course name and the star line.
   The star line leads with glyph 0xf0 when the star is collected or
   gLevelClearActive is set, and with 0xf1 otherwise. */
void Message::DrawCourseTitle(u32 course) {
    u16 tile = 0x200;
    u16 mapPos = 0x80;

    data_0209d660 = 0;
    ResetGlobals();
    data_0209d6a8 = 0;
    gMsgLineOffsetX = 0;

    MI_CpuClear32((u8 *)G2_GetBG3CharPtr() + 0x4000, 0x2000);
    MI_CpuFill16(G2_GetBG3ScrPtr(), 0x2ff, 0x800);
    SetBg3Offset(0, 0);

    if (course < 0xf) {
        MessageEntry *ep = &gMessageEntries[0x28d];
        s32 base;
        s32 num;
        s32 n;
        s32 i;
        u16 *p;

        gCurrentMsgEntry = (u8 *)ep;
        base = gMessageBankBase + 0x28 + gMessageInfoSection->sectionSize;
        gCurrentMsgText = base + ep->textOffset;
        Message::LayoutLine();
        Message::AddChar(0x4d);

        num = (course + 1) & 0xff;
        if (num / 10 != 0)
            Message::AddChar(gDigitGlyphs[num / 10]);
        Message::AddChar(gDigitGlyphs[num % 10]);

        data_0209d6a8 = (gMsgLineWidth + 7) / 8;
        DrawLine(data_0209d6a8);
        data_0209d6c0 = 1;
        n = data_0209d6a8;
        p = (u16 *)G2_GetBG3ScrPtr() + (mapPos + ((0x20 - n) >> 1));
        for (i = 0; i < n; i++) {
            p[i] = (tile + i);
            (p + i)[0x20] = (n + (tile + i));
        }
        mapPos += 0x40;
        tile += (u16)(n * 2);
    }

    if (gLevelClearActive != 0 && course < 0x15 || gLevelClearActive == 0) {
        s32 n;
        s32 t;
        u16 *p;
        s32 i;

        if (gLevelClearActive != 0 && course >= 0xf)
            mapPos = 0x100;
        else if (course >= 0xf)
            mapPos = 0x140;

        gMsgLineOffsetX = 0;
        gMsgLineGlyphCount = 0;
        gCurrentMsgEntry = (u8 *)((char *)gMessageEntries + (course + 0x196) * 8);
        {
            s32 sum =
                gMessageBankBase + 0x28 + gMessageInfoSection->sectionSize +
                ((MessageEntry *)((char *)gMessageEntries + (course + 0x196) * 8))->textOffset;
            gCurrentMsgText = sum;
            gCurrentMsgText += 3;
        }
        Message::LayoutLine();

        n = (u8)((gMsgLineWidth + 7) / 8);
        DrawLine(n);
        p = (u16 *)G2_GetBG3ScrPtr() + (mapPos + ((0x20 - n) >> 1));
        /* The counter is set up behind the loop's entry test, as written
           here; a for loop starts it ahead of the test (10 words differ). */
        i = 0;
        if (i < n) {
            t = tile;
            do {
                p[i] = t;
                (p + i)[0x20] = (n + t);
                t++;
                i++;
            } while (i < n);
        }
        data_0209d6a8 += n;
        data_0209d6c0 = 1;
        tile += (u16)(n * 2);
        mapPos += 0x40;
    }

    if (course < 0xf || gLevelClearActive != 0 && (course < 0xf || course >= 0x15)) {
        s32 n;
        s32 t;
        u16 *p;
        s32 i;

        gMsgLineOffsetX = 0;
        gMsgGlyphShift = 0;
        data_0209d704 = 0;
        gMsgLineGlyphCount = 0;
        gMsgLineWidth = 0;
        MI_CpuClear32(data_0209d74c, 0xf00);
        data_0209d6b8 = 1;
        if (IsStarCollected(course, gCurrentStarId) || gLevelClearActive != 0)
            Message::AddChar(0xf0);
        else
            Message::AddChar(0xf1);
        gMsgLineOffsetX += data_0208f074[0xf0];
        Message::AddChar(0x4d);
        gMsgLineOffsetX += data_0208f074[0x4d];
        if (course < 0xf) {
            if (gLevelClearActive != 0) {
                s32 off = course * 7 + 0x1b3;
                gCurrentMsgEntry = (u8 *)&gMessageEntries[off + gCollectedStarId];
            } else {
                s32 off = course * 7 + 0x1b3;
                gCurrentMsgEntry = (u8 *)&gMessageEntries[off + gCurrentStarId];
            }
            mapPos = 0x140;
        } else {
            gCurrentMsgEntry = (u8 *)&gMessageEntries[0x21d];
            mapPos = 0x100;
        }
        {
            s32 base = gMessageBankBase + 0x28 + gMessageInfoSection->sectionSize;
            gCurrentMsgText = base + ((MessageEntry *)gCurrentMsgEntry)->textOffset;
        }
        Message::LayoutLine();
        gMsgLineOffsetX = 0;

        n = (u8)((gMsgLineWidth + 7) / 8);
        DrawLine(n);
        p = (u16 *)G2_GetBG3ScrPtr() + (mapPos + ((0x20 - n) >> 1));
        i = 0;
        if (i < n) {
            t = tile;
            do {
                p[i] = t;
                (p + i)[0x20] = (n + t);
                t++;
                i++;
            } while (i < n);
        }
        data_0209d6a8 += n;
        data_0209d6c0 = 1;
        tile += (u16)(n * 2);
        mapPos += 0x40;
    }

    if (gLevelClearActive != 0) {
        s32 n;
        u16 *p;
        s32 i;

        if (course < 0xf || course >= 0x15)
            gCurrentMsgEntry = (u8 *)&gMessageEntries[0x28c];
        else
            gCurrentMsgEntry = (u8 *)&gMessageEntries[0x2b3];
        data_0209d6b8 = 0;
        {
            s32 base = gMessageBankBase + 0x28 + gMessageInfoSection->sectionSize;
            gCurrentMsgText = base + ((MessageEntry *)gCurrentMsgEntry)->textOffset;
        }
        Message::LayoutLine();

        n = (u8)((gMsgLineWidth + 7) / 8);
        DrawLine(n);
        p = (u16 *)G2_GetBG3ScrPtr() + (mapPos + ((0x20 - n) >> 1));
        for (i = 0; i < n; i++) {
            p[i] = (tile + i);
            (p + i)[0x20] = (n + (tile + i));
        }
        data_0209d6a8 += n;
        data_0209d6c0 = 1;
        return;
    }

    if (course >= 0xf)
        return;

    data_0209d6b8 = 0;
    {
        MessageEntry *ep = &gMessageEntries[0x28e];
        s32 base;
        s32 n;
        u16 *p;
        s32 i;

        gCurrentMsgEntry = (u8 *)ep;
        base = gMessageBankBase + 0x28 + gMessageInfoSection->sectionSize;
        gCurrentMsgText = base + ep->textOffset;
        Message::LayoutLine();

        n = (u8)((gMsgLineWidth + 7) / 8);
        DrawLine(n);
        p = (u16 *)G2_GetBG3ScrPtr() + ((u16)(mapPos + 0x40) + ((0x20 - n) >> 1));
        for (i = 0; i < n; i++) {
            p[i] = (tile + i);
            (p + i)[0x20] = (n + (tile + i));
        }
    }
}

void Message::DisplayPauseText(unsigned short n, unsigned char b)
{
    DrawCourseTitle(b);
    gCurrentMsgId = n;
    data_0209d6a8 = 0;
    data_0209d668 = 1;
    MI_CpuClear32((u8 *)G2S_GetBG0CharPtr() + 0x4000, 0x2000);
    MI_CpuFill16(G2S_GetBG0ScrPtr(), 0x2ff, 0x800);
    Message_DrawCenteredLine(0x80, 0x20);
    gCurrentMsgId = gCurrentMsgId + 1;
    Message_DrawCenteredLine(0x260, 0x20);
    gCurrentMsgId = gCurrentMsgId + 1;
    Message_DrawCenteredLine(0x120, 0x20);
    gCurrentMsgId = 0x28b;
    Message_DrawCenteredLine(0x1c0, 0x20);
}

void Message::DisplayDontSaveText(unsigned short n)
{
    data_0209d660 = 0;
    ResetGlobals();
    data_0209d668 = 1;
    data_0209d6a8 = 0;
    MI_CpuClear32((u8 *)G2S_GetBG0CharPtr() + 0x4000, 0x2000);
    MI_CpuFill16(G2S_GetBG0ScrPtr(), 0x2ff, 0x800);
    gCurrentMsgId = n;
    DrawCenteredLines(0x105, 0xb0);
    gCurrentMsgId = 0x293;
    data_0209d6a8 = data_0209d6a8 << 1;
    Message_DrawCenteredLine(0x285, 0xa);
    gCurrentMsgId = gCurrentMsgId + 1;
    Message_DrawCenteredLine(0x291, 0xa);
}

/* DisplayThreeLines: clears sub BG0 and draws three centred lines in two possible orders
 * (arg 0: 0x160, 0x200, 0xc0; otherwise 0xc0, 0x160, 0x200), bumping gCurrentMsgId between
 * them; DisplayLevelClearText calls it with 1
 */
void Message::DisplayThreeLines(int arg) {
    MI_CpuClear32((u8 *)G2S_GetBG0CharPtr() + 0x4000, 0x2000);
    MI_CpuFill16(G2S_GetBG0ScrPtr(), 0x2ff, 0x800);
    if (arg == 0) {
        Message_DrawCenteredLine(0x160, 0x20);
        gCurrentMsgId = gCurrentMsgId + 1;
        Message_DrawCenteredLine(0x200, 0x20);
        gCurrentMsgId = gCurrentMsgId + 1;
        Message_DrawCenteredLine(0xc0, 0x20);
    } else {
        Message_DrawCenteredLine(0xc0, 0x20);
        gCurrentMsgId = gCurrentMsgId + 1;
        Message_DrawCenteredLine(0x160, 0x20);
        gCurrentMsgId = gCurrentMsgId + 1;
        Message_DrawCenteredLine(0x200, 0x20);
    }
}

void Message::DisplaySaveMenuText(u16 msgID)
{
    gCurrentMsgId = msgID;
    data_0209d660 = 0;
    ResetGlobals();
    data_0209d6a8 = 0;
    data_0209d668 = 1;
    DisplayThreeLines(0);
}

void Message::DisplayText(int t) {
    int idx;
    int i;
    u16 *map;
    int cnt, mapPos;
    int base;

    gCurrentMsgId = t;
    data_0209d660 = 0;
    ResetGlobals();

    base = gMessageBankBase;
    idx = gCurrentMsgId;
    gMsgBoxStyle = 1;
    data_0209d6c0 = 0;
    data_0209d668 = 0;
    data_0209d6a8 = 0;
    gCurrentMsgEntry = (u8 *)((char *)gMessageEntries + idx * 8);
    gCurrentMsgText = base + 0x28 + gMessageInfoSection->sectionSize +
                      ((MessageEntry *)((char *)gMessageEntries + idx * 8))->textOffset;

    MI_CpuClear32((u8 *)G2_GetBG3CharPtr() + 0x4000, 0x2000);

    MI_CpuFill16(G2_GetBG3ScrPtr(), 0x2ff, 0x800);

    if (t != 0x1b3) {
        MeasureLine(0);
        data_0209d6a8 = ((gMsgLineWidth + 7) / 8);
        gMsgLineOffsetX = 0;
        mapPos = 0x107;
    } else {
        gCurrentMsgText += 3;
        MeasureLine(0);
        gMsgLineOffsetX = ((176 - gMsgLineWidth) >> 1);
        data_0209d6a8 = 0x16;
        gMsgGlyphShift = gMsgLineOffsetX & 7;
        mapPos = 0x105;
    }

    map = (u16 *)G2_GetBG3ScrPtr() + mapPos;
    cnt = data_0209d6a8;
    for (i = 0; i < cnt; i++) {
        u16 *lower = map + 0x20;
        map[i] = (i + 0x200);
        lower[i] = (i + 0x200 + cnt);
    }

    LayoutLine();
    DrawLine(data_0209d6a8);
}

void Message::Display(unsigned int msg)
{
    data_0209d660 = 0;
    ResetGlobals();
    MI_CpuClear32((u8 *)G2_GetBG3CharPtr() + 0x4000, 0x2000);
    MI_CpuFill16(G2_GetBG3ScrPtr(), 0x2ff, 0x800);
    DisplayText(msg);
    gCurrentMsgId = 0x276;
    gMsgBoxStyle = 0;
    data_0209d668 = 1;
    data_0209d6a8 = 0;
    MI_CpuClear32((u8 *)G2S_GetBG0CharPtr() + 0x4000, 0x2000);
    MI_CpuFill16(G2S_GetBG0ScrPtr(), 0x2ff, 0x800);
    Message_DrawCenteredLine(0xa0, 0x20);
    gCurrentMsgId = 0x279;
    Message_DrawCenteredLine(0x140, 0x20);
    gCurrentMsgId = 0x28b;
    Message_DrawCenteredLine(0x1e0, 0x20);
    gCurrentMsgId = 0x28f;
    Message_DrawCenteredLine(0x280, 0x20);
}

void Message::DisplayStarNameForStarSelect(unsigned int msg)
{
    int idx;
    u16* q;
    int i;

    gCurrentMsgId = (msg + (SublevelToLevel(gNextSublevel) * 7 + 0x1b4));
    data_0209d660 = 0;
    ResetGlobals();

    idx = gCurrentMsgId;
    data_0209d6c0 = 2;
    gMsgBoxStyle = 1;
    gCurrentMsgEntry = (u8 *)((char *)gMessageEntries + idx * 8);
    gCurrentMsgText = gMessageBankBase + 0x28 + gMessageInfoSection->sectionSize +
                      ((MessageEntry *)((char *)gMessageEntries + idx * 8))->textOffset;
    MeasureLine(0);

    gMsgLineOffsetX = (256 - gMsgLineWidth) / 2;
    data_0209d6a8 = 0x20;

    MI_CpuClear32((u8 *)G2_GetBG3CharPtr() + 0x5000, 0x800);

    q = (u16 *)G2_GetBG3ScrPtr() + 0xc0;
    for (i = 0; i < 64; i++) {
        q[i] = (i + 0x280);
    }

    LayoutLine();
    DrawLine(data_0209d6a8);
}

/* Shows the course name on the star-select screen (message base + 0x196)
   on BG3, centred across the screen in a two-row strip of map entries.
   Main courses (message < 0x1a5) also get a second line, message 0x28e,
   centred in 0xd2 pixels. */
void Message::DisplayCourseNameForStarSelect(u32 base)
{
    int idx;
    int sum;
    u16 *map;
    int i;
    int j;

    gCurrentMsgId = (base + 0x196);
    data_0209d660 = 0;
    ResetGlobals();

    idx = gCurrentMsgId;
    gCurrentMsgEntry = (u8 *)((char *)gMessageEntries + idx * 8);
    sum = gMessageBankBase + 0x28 + gMessageInfoSection->sectionSize +
          ((MessageEntry *)((char *)gMessageEntries + idx * 8))->textOffset;
    gCurrentMsgText = sum;
    gCurrentMsgText += 3;
    MeasureLine(0);

    gMsgLineOffsetX = ((256 - gMsgLineWidth) / 2);
    data_0209d6a8 = 0x20;

    MI_CpuClear32((u8 *)G2_GetBG3CharPtr() + 0x4000, 0x2000);
    MI_CpuFill16(G2_GetBG3ScrPtr(), 0x2ff, 0x800);

    if (gCurrentMsgId >= 0x1a5) {
        gMsgBoxStyle = 0;
        map = (u16 *)G2_GetBG3ScrPtr() + 0x200;
    } else {
        gMsgBoxStyle = 1;
        map = (u16 *)G2_GetBG3ScrPtr() + 0x260;
    }
    for (i = 0; i < 64; i++)
        map[i] = i + 0x200;

    SetSubBg1Offset(0, 0);
    LayoutLine();
    DrawLine(data_0209d6a8);

    if (gCurrentMsgId >= 0x1a5)
        return;

    data_0209d6c0 = 1;
    {
        MessageEntry *e = &gMessageEntries[0x28e];
        gCurrentMsgEntry = (u8 *)e;
        sum = gMessageBankBase + 0x28;
        sum += gMessageInfoSection->sectionSize;
        sum += e->textOffset;
        gCurrentMsgText = sum;
    }
    MeasureLine(0);

    gMsgLineOffsetX = ((210 - gMsgLineWidth) / 2);
    data_0209d6a8 = 0x20;

    MI_CpuClear32((u8 *)G2_GetBG3CharPtr() + 0x4800, 0x800);

    map = (u16 *)G2_GetBG3ScrPtr() + 0x120;
    for (j = 0; j < 64; j++)
        map[j] = j + 0x240;

    LayoutLine();
    DrawLine(data_0209d6a8);
}

void Message::ResetGlobals(void) {
    data_0209d6c0 = 0;
    data_0209d6b4 = 0;
    data_0209d69c = 0;
    data_0209d694 = 0;
    data_0209d6bc = 1;
    gMsgChoiceIndex = 0;
    gMessageResult = 0;
    data_0209d6b8 = 0;
    gMsgBoxStyle = 0;
    data_0209d668 = 0;
    gIsSavingMessageDisplayed = 0;
    gSaveMessageTimer = 0;
    data_0209d6a8 = 0;
    gMsgLineOffsetX = 0;
    gMsgAdvanceRequested = 0;
    data_0209d690 = 0;
    gIsMessageDisappearing = 0;
}

void Message::DisplaySaving(unsigned short n)
{
    u16 *map;
    int i;
    int cols;
    int rem;
    int idx;
    unsigned tiles;
    MessageEntry *base;
    MessageEntry *entry;

    gCurrentMsgId = n;
    ResetGlobals();

    gSaveMessageTimer = 60;
    data_0209d660 = 1;
    gIsSavingMessageDisplayed = 1;
    gMsgBoxWinLeft = 0x7f;
    gMsgBoxWinTop = 0x87;
    gMsgBoxStyle = 0;
    func_02012790(4);

    idx = gCurrentMsgId;
    base = gMessageEntries;
    entry = (MessageEntry *)((char *)base + idx * 8);
    gCurrentMsgEntry = (u8 *)entry;
    gCurrentMsgText = gMessageBankBase + 0x28 + gMessageInfoSection->sectionSize +
                      ((MessageEntry *)((char *)base + idx * 8))->textOffset;

    tiles = entry->width / 8;
    data_0209d6a8 = ((int)(tiles * 9 + 7) / 8); /* an eighth wider than the text */
    gMsgBoxLeft = ((0x20 - (data_0209d6a8 + 2)) / 2 * 8);
    gMsgBoxCenterX = 0x7f;
    gMsgBoxCenterY = 0x43;
    gMsgBoxTop = (0x44 - (entry->lineCount * 2 + 1) * 8 / 2);
    gMsgBoxWinLeft = 0x7f;
    gMsgBoxWinTop = 0x43;
    gMsgBoxOpenStep = 0;
    gMsgLineOffsetX = 0;

    MI_CpuClear32((u8 *)G2_GetBG3CharPtr() + 0x4000, 0x2000);
    MI_CpuFill16(G2_GetBG3ScrPtr(), 0x2ff, 0x800);

    map = (u16 *)G2_GetBG3ScrPtr() + 0x21;
    SetBg3Offset(-gMsgBoxLeft, 4 - gMsgBoxTop);

    cols = data_0209d6a8;
    for (i = 0; i < cols * ((MessageEntry *)gCurrentMsgEntry)->lineCount * 2; i++) {
        rem = i % cols;
        map[rem] = (u16)(i + 0x200);
        if (cols - 1 == rem)
            map += 0x20;
    }

    while (data_0209d6bc < 4)
        Message::Update();

    {
        int b = gMainScreenLayers | 0x20;
        gNextActorUpdateMask |= 0x80000000u;
        G2_SetBlendBrightness(b, -8);
    }

    {
        u8 planes = gMainScreenLayers;
        G2_SetWnd0InsidePlane(planes | GX_WND_PLANEMASK_BG3, 1);
        G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 |
                                  GX_WND_PLANEMASK_OBJ,
                              0);
    }

    G2_SetWnd0Position(gMsgBoxWinLeft, gMsgBoxWinTop, gMsgBoxCenterX * 2 - gMsgBoxWinLeft + 1,
                       gMsgBoxCenterY * 2 - gMsgBoxWinTop + 1);
    GX_SetVisibleWnd(GX_WNDMASK_W0);
    gMainScreenLayers |= DISPLAY_LAYER_BG3;
    GX_SetVisiblePlane(gMainScreenLayers);
}

/* CloseDemoMessage: clears DISPLAY_LAYER_BG3 from gMainScreenLayers; daDemo_c's script op
 * calls it when the message box's opacity has faded to 0 (the counterpart of
 * OpenDemoMessage)
 */
void Message::CloseDemoMessage(void) {
    gMainScreenLayers &= ~DISPLAY_LAYER_BG3;
}

/* Shows a credit text (message arg + 0x24e) on the sub screen's BG0: clears
   all of BG0's character tiles, then lays the message out one 32-tile line
   at a time, centred vertically on the screen. A negative arg only clears. */
void Message::DisplayCreditText(int arg) {
    int lines;
    int top;
    int idx;
    int charOffset;
    char *chars;
    char *line;

    ResetGlobals();
    data_0209d660 = 0;
    gMsgBoxStyle = 0;
    data_0209d690 = 1;
    chars = (char *)G2S_GetBG0CharPtr();
    MI_CpuClear32(chars, 0x8000);
    if (arg < 0)
        return;

    gCurrentMsgId = (arg + 0x24e);
    idx = gCurrentMsgId;
    gCurrentMsgEntry = (u8 *)((char *)gMessageEntries + idx * 8);
    gCurrentMsgText = gMessageBankBase + 0x28 + gMessageInfoSection->sectionSize +
                      ((MessageEntry *)((char *)gMessageEntries + idx * 8))->textOffset;
    data_0209d6a8 = 0x20;
    gMsgBoxOpenStep = 0;
    gMsgLineOffsetX = 0;
    lines = ((MessageEntry *)((char *)gMessageEntries + idx * 8))->lineCount;
    top = 0xc - lines;
    charOffset = (u16)(top << 10);
    data_0209d6e0 = (top << 5);
    while (data_0209d6bc != 8) {
        MeasureLine(0);
        gMsgLineOffsetX = (256 - gMsgLineWidth) >> 1;
        line = (char *)G2S_GetBG0CharPtr() + charOffset;
        MI_CpuClear32(line, 0x800);
        Message::LayoutLine();
        DrawLine(0x20);
        charOffset = (u16)(charOffset + 0x800);
        data_0209d6e0 = data_0209d6e0 + 0x40;
    }
}

/* ResetSubBg0ScreenMap: writes scr[i] = i over the 1024 entries of sub BG0's screen, an
 * identity tile map; daDemo_c's StaffRoll::StartCredit runs it before DisplayCreditText
 */
void Message::ResetSubBg0ScreenMap(void) {
    u16 *scr = (u16 *)G2S_GetBG0ScrPtr();
    int i = 0;
    do {
        scr[i] = i;
        i++;
    } while (i < 1024);
}

/* OpenDemoMessage: opens message entry 0 with a fixed window (gMsgBoxWinLeft 0x7f,
 * gMsgBoxWinTop 0x87) and style 1, as OpenMessage does for a given id; called by the
 * daDemo_c script op that places the box in the scene
 */
void Message::OpenDemoMessage(void) {
    int idx;
    u16* q;
    int i, cnt, rem, div;
    u8* bcPtr;

    gCurrentMsgId = 0;
    ResetGlobals();

    idx = gCurrentMsgId;
    gMsgBoxWinLeft = 0x7f;
    gMsgBoxWinTop = 0x87;
    data_0209d660 = 0;
    gMsgBoxStyle = 1;
    gCurrentMsgEntry = (u8 *)((char *)gMessageEntries + idx * 8);
    gCurrentMsgText = gMessageBankBase + 0x28 + gMessageInfoSection->sectionSize +
                      ((MessageEntry *)((char *)gMessageEntries + idx * 8))->textOffset;

    data_0209d6a8 = ((((((MessageEntry *)gCurrentMsgEntry)->width / 8) * 9) + 7) / 8);
    gMsgBoxOpenStep = 0;
    gMsgLineOffsetX = 0;

    MI_CpuClear32((u8 *)G2_GetBG3CharPtr() + 0x4000, 0x2000);

    MI_CpuFill16(G2_GetBG3ScrPtr(), 0x2ff, 0x800);

    q = (u16 *)G2_GetBG3ScrPtr() + 0x21;
    div = data_0209d6a8;
    cnt = div * ((MessageEntry *)gCurrentMsgEntry)->lineCount * 2;
    for (i = 0; i < cnt; i++) {
        rem = i % div;
        q[rem] = (i + 0x200);
        if (div - 1 == rem) {
            q += 0x20;
        }
        cnt = div * ((MessageEntry *)gCurrentMsgEntry)->lineCount * 2;
    }

    bcPtr = &data_0209d6bc;
    while (*bcPtr < 4) {
        Message::Update();
    }
    SetBg3Offset(-0x11, -0x3c);
    gMainScreenLayers |= DISPLAY_LAYER_BG3;
}

static inline int IsKuppaScriptRunning() {
    return gRunningKuppaScript != 0;
}

static inline int IsGameMode(int mode) {
    return gGameMode == mode;
}

/* Opens message msgID. Places the box one of three ways: against the left edge in
   game mode 0 before the intro is done (unless a Kuppa script runs), low on
   the screen in game mode 2, and centred otherwise. Then clears the target
   screen's text tiles and map, lays the box's tiles out row by row from tile
   0x200 (0x2200 on the sub screen), and pumps Message::Update until the
   open state reaches 4. */
void Message::OpenMessage(int msgID) {
    MessageEntry *entry;
    u8 disp2;
    u8 t;
    u16 *map;
    s32 tile;
    u8 divisor;
    s32 i;

    if (gMessageInfoSection->messageCount <= (u16)msgID)
        return;

    gCurrentMsgId = msgID;
    ResetGlobals();

    data_0209d660 = 1;
    gMsgBoxWinLeft = 0x7f;
    gMsgBoxWinTop = 0x87;
    if (gCurrentMsgId >= 0x2a && gCurrentMsgId < 0x83) {
        gMsgBoxStyle = 1;
        func_02012790(0x20);
    } else {
        gMsgBoxStyle = 0;
        if (!IsGameMode(2))
            func_02012790(4);
    }

    entry = &gMessageEntries[gCurrentMsgId];
    gCurrentMsgEntry = (u8 *)entry;
    {
        s32 ev = entry->textOffset;
        s32 sum = gMessageBankBase + 0x28 + gMessageInfoSection->sectionSize;
        gCurrentMsgText = sum + ev;
    }
    data_0209d6a8 = ((entry->width + 7) / 8);

    if (IsGameMode(0) && !(gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) &&
        !IsKuppaScriptRunning()) {
        gMsgBoxLeft = 0x10;
        gMsgBoxTop = 0x64;
        gMsgBoxCenterX = ((((data_0209d6a8 + 2) / 2) * 8) + 0xf);
        gMsgBoxCenterY = ((((entry->lineCount * 2 + 1) * 8) / 2) + 0x63);
        gMsgBoxWinLeft = gMsgBoxCenterX;
        gMsgBoxWinTop = gMsgBoxCenterY;
    } else if (IsGameMode(2)) {
        gMsgBoxLeft = (((0x20 - (data_0209d6a8 + 2)) / 2) * 8);
        gMsgBoxCenterX = 0x7f;
        gMsgBoxTop = 0xa0;
        gMsgBoxCenterY = ((((entry->lineCount) * 16) / 2) + 0x9f);
        gMsgBoxWinLeft = 0x7f;
        gMsgBoxWinTop = gMsgBoxCenterY;
    } else {
        gMsgBoxLeft = (((0x20 - (data_0209d6a8 + 2)) / 2) * 8);
        gMsgBoxCenterX = 0x7f;
        gMsgBoxCenterY = 0x63;
        gMsgBoxTop = (0x64 - (((entry->lineCount * 2 + 2) * 8) / 2));
        gMsgBoxWinLeft = 0x7f;
        gMsgBoxWinTop = 0x63;
        if (ShouldLowerMusic() != 0)
            Sound::ChangeMusicVolume(0x40, 0xc999);
    }

    gMsgBoxOpenStep = 0;
    gMsgLineOffsetX = 0;
    if (data_0209d698 == 2) {
        MI_CpuClear32((u8 *)G2_GetBG1CharPtr() + 0x4000, 0x4000);
        MI_CpuFill16((u16 *)G2_GetBG1ScrPtr() + 0x100, 0x3ff, 0x400);
        map = (u16 *)G2_GetBG1ScrPtr() + 0x127;
        SetBg1Offset(0, 0);
        tile = 0x200;
        data_0209d660 = 0;
    } else if (data_0209d698 == 1) {
        MI_CpuClear32((u8 *)G2S_GetBG1CharPtr() + 0x4000, 0x2000);
        MI_CpuFill16(G2S_GetBG1ScrPtr(), 0x22ff, 0x800);
        map = (u16 *)G2S_GetBG1ScrPtr() + 0x21;
        SetSubBg1Offset(4 - gMsgBoxLeft, 4 - gMsgBoxTop);
        tile = 0x2200;
    } else {
        MI_CpuClear32((u8 *)G2_GetBG3CharPtr() + 0x4000, 0x3000);
        MI_CpuFill16(G2_GetBG3ScrPtr(), 0x37f, 0x800);
        map = (u16 *)G2_GetBG3ScrPtr() + 0x21;
        if (IsGameMode(2))
            SetBg3Offset(-gMsgBoxLeft, 8 - gMsgBoxTop);
        else
            SetBg3Offset(-gMsgBoxLeft, 4 - gMsgBoxTop);
        tile = 0x200;
    }

    divisor = data_0209d6a8;
    for (i = 0; i < (divisor * ((MessageEntry *)gCurrentMsgEntry)->lineCount * 2); i++) {
        s32 rem = i % divisor;
        map[rem] = tile;
        if (divisor - 1 == rem)
            map += 0x20;
        tile++;
    }

    while ((t = data_0209d6bc) < 4)
        Message::Update();
    data_0209d6ac = t;

    disp2 = data_0209d698;
    if (disp2 == 2) {
        gMainScreenLayers |= DISPLAY_LAYER_BG1;
        GX_SetVisiblePlane(gMainScreenLayers);
        return;
    }
    if (disp2 == 1) {
        G2S_SetBlendBrightness(gSubScreenLayers | 0x20, -7);
        G2S_SetWnd0InsidePlane(gSubScreenLayers | GX_WND_PLANEMASK_BG1, 1);
        G2S_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 |
                                   GX_WND_PLANEMASK_OBJ,
                               0);
        G2S_SetWnd0Position(gMsgBoxWinLeft, gMsgBoxWinTop, gMsgBoxCenterX * 2 - gMsgBoxWinLeft + 1,
                            gMsgBoxCenterY * 2 - gMsgBoxWinTop + 1);
        GXS_SetVisibleWnd(GX_WNDMASK_W0);
        gSubScreenLayers |= 2;
        GXS_SetVisiblePlane(gSubScreenLayers);
        return;
    }

    if (gCurrentMsgId >= 0x2a && gCurrentMsgId < 0x83) {
        G2_SetBlendBrightness(gMainScreenLayers & ~0x38, 7);
    } else {
        G2_SetBlendBrightness(gMainScreenLayers & ~0x38, -8);
    }
    G2_SetWnd0InsidePlane(gMainScreenLayers | GX_WND_PLANEMASK_BG3, 1);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 |
                              GX_WND_PLANEMASK_OBJ,
                          0);
    G2_SetWnd0Position(gMsgBoxWinLeft, gMsgBoxWinTop, gMsgBoxCenterX * 2 - gMsgBoxWinLeft + 1,
                       gMsgBoxCenterY * 2 - gMsgBoxWinTop + 1);
    data_0209d6bc = 0;
    GX_SetVisibleWnd(GX_WNDMASK_W0);
    gMainScreenLayers |= DISPLAY_LAYER_BG3;
    GX_SetVisiblePlane(gMainScreenLayers);
}

/* Whether opening this message lowers the music (OpenMessage) and closing it
   restores it (UpdateWindow). Not while PrepareTalk has already lowered it
   (data_0209d664, the byte after the shared reset flag at data_0209d660),
   not in game mode 2, and not for the message ids listed. */
int Message::ShouldLowerMusic(void) {
    short v;
    unsigned int b;
    if (data_0209d664 != 0) goto no;
    b = (gGameMode == 2);
    if (b != 0) goto no;
    v = gCurrentMsgId;
    if (v == 0xcc) goto no;
    if (v == 0xce) goto no;
    if (v == 0xd0) goto no;
    if (v == 0xd3) goto no;
    if (v == 0xd4) goto no;
    if (v == 0xd5) goto no;
    if (v == 0xd6) goto no;
    if (v == 0xdb) goto no;
    if (v == 0xdc) goto no;
    if (v == 0xdd) goto no;
    if (v == 0xde) goto no;
    if (v == 0xe3) goto no;
    if (v == 0xe4) goto no;
    if (v == 0xe5) goto no;
    if (v == 0xe6) goto no;
    return 1;
no:
    return 0;
}

struct Pair { unsigned short v; unsigned short pad; };

extern "C" int ObjectMessageIDToActualMessageID(s16 id) {
    int i;
    extern struct Pair data_0208eeec[];
    extern struct Pair data_0208eeee[];
    for (i = 0x61; i > 0; i--) {
        if (data_0208eeec[i].v > id && data_0208eeec[i - 1].v <= id) {
            return (unsigned short)((id - data_0208eeec[i - 1].v) + data_0208eeee[i - 1].v);
        }
    }
    return id;
}

void Message::OpenObjectMessage(s16 objectMsgID) {
    s16 id = ObjectMessageIDToActualMessageID(objectMsgID);
    OpenMessage(id);
}

void Message::ResetAllGlobals()
{
    ResetGlobals();
    data_0209d660 = 0;
}

enum LoadFont_AssetId { ASSET_D_2D_MARIO_3DFONT_NCL_BIN = 0x0237 };

extern "C" void LoadFont(unsigned char arg) {
    void *file;
    void *chars;
    data_0209d698 = arg;
    chars = LoadFile(0x980e);
    if (data_0209d698 == 2) {
        LoadFileAt(0x980e, Mg_GetWorkBuffer());
        data_0209d6f8 = Mg_GetWorkBuffer();
        file = LoadFile(ASSET_D_2D_MARIO_3DFONT_NCL_BIN);
        /* colours 1.. of the palette; colour 0 stays the backdrop */
        GX_LoadBGPltt((u16 *)file + 1, 2, 0x20);
        Deallocate(file);
    } else if (data_0209d698 == 1) {
        MI_CpuCopy32(chars, G2S_GetBG1CharPtr(), 0x4000);
        file = LoadFile(ASSET_D_2D_MARIO_3DFONT_NCL_BIN);
        GXS_LoadBGPltt(file, 0x40, 0x20);
        Deallocate(file);
    } else {
        MI_CpuCopy32(chars, G2_GetBG3CharPtr(), 0x4000);
        file = LoadFile(0x980d);
        DecompressLZ16(file, (u8 *)G2_GetBG3CharPtr() + 0x8000);
        Deallocate(file);
    }
    Deallocate(chars);
    data_0209d660 = 0;
    gCurrentMsgId = -1;
}

/* Loads the message bank for the console's language and splits it with
   SetTextGlobals. The VS build's Message::LoadTextVS has the same descending
   language chain, but points at text tables linked into arm9 instead of
   loading a file. */
void Message::LoadText() {
    if (GetOwnerLanguage() == 5) {
        gMessageBankBase = (int)LoadFile(MESSAGE_BANK_SPN_ASSET);
    } else if (GetOwnerLanguage() == 4) {
        gMessageBankBase = (int)LoadFile(MESSAGE_BANK_ITL_ASSET);
    } else if (GetOwnerLanguage() == 3) {
        gMessageBankBase = (int)LoadFile(MESSAGE_BANK_GMN_ASSET);
    } else if (GetOwnerLanguage() == 2) {
        gMessageBankBase = (int)LoadFile(MESSAGE_BANK_FRN_ASSET);
    } else {
        gMessageBankBase = (int)LoadFile(MESSAGE_BANK_ENG_ASSET);
    }
    SetTextGlobals();
}
