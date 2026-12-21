/* Hand-edited, against evidence. This file used to carry the
 * "AUTO-GENERATED ... by tools/gen_header.py" banner, which was never true --
 * see notes/runbook-type-reconstruction.md section 2.
 *
 * class OAM: 7 matched functions, 5 evidenced fields.
 * Offsets/widths are observed, not guessed. Gaps are explicit padding.
 * Field NAMES are placeholders - renaming cannot change codegen.
 *
 * OAM is NOT polymorphic -- no RTTI record, no vtable, no ctor or dtor -- so the
 * key-function rule (runbook section 7) does not apply and its methods migrate
 * freely. They are STATIC: the ROM bodies take no `this` and drive the hardware
 * OAM buffers through file globals.
 *
 * Render's int overloads are declared below with no parameter names: a named
 * parameter renumbers @NNN in every includer.
 *
 * OamAttr now lives in include/OamAttr.h -- eleven files that each carried their own
 * copy of the 4 x u16 layout share it, and the `OamAttri` misspelling is retired. See
 * that header for the field evidence and for why it is deliberately dependency-free.
 *
 * THIS HEADER STILL FORWARD-DECLARES IT RATHER THAN INCLUDING IT. A pointer
 * parameter needs only the forward declaration, so every method below can be declared
 * without forcing a definition on anyone; the 68 files that merely pass an OamAttr*
 * around never need it. Bit-level access to the eight bytes goes through NitroSDK's
 * GXOamAttr (include/nitro/gx/gxcommon.h), which src/engine/oam/OAM.cpp binds in each
 * body. */
#ifndef OAM_H
#define OAM_H
#include "types.h"
struct OamAttr;   /* fwd only -- see the note above */
struct Matrix2x2; /* fwd only -- a pointer parameter needs no more, and the two
                     files that pass one keep their own 4 x s32 definition */
struct OamTmp;    /* fwd only -- EnableSubOAM's caller passes one and the body
                     does not read it */
union GXOamAttr;  /* fwd only -- the staging buffers below; NitroSDK's
                     include/nitro/gx/gxcommon.h defines it */

struct OAM {
    u8  pad_000[0xa8];
    s32 unk_0a8;            /* 0x0a8 */
    u8  pad_0ac[0x45b4];
    u8  unk_4660;           /* 0x4660 */
    u8  pad_4661[0x23];
    u8  unk_4684;           /* 0x4684 */
    u8  pad_4685[0xb];
    u8  unk_4690;           /* 0x4690 */
    u8  pad_4691[0x23];
    s32 unk_46b4;           /* 0x46b4 */
#ifdef __cplusplus
    /* Static -- no `this`; see the header note. Parameter types are read off the
       mangled name, not chosen: `Eii` is (int, int), `Ev` is (). */
    static u8 GetObjWidth(int shape, int sizeBits);
    static u8 GetObjHeight(int shape, int sizeBits);
    static u32 EnableSubOAM(OamTmp *);
    static void Flush();
    static void Load();
    static void Reset();
    /* Returns the affine-slot index, or -1 when the table is full. `count' is the
       live entry count and is advanced by 4 -- one OAM entry per matrix
       coefficient, which is also why the search strides by 4. */
    static int LoadAffineParams(OamAttr* attr, int* count, Matrix2x2* mtx);
    static void Render(bool draw, OamAttr* obj, int x, int y, int palette, int priority, Matrix2x2* mtx);
    /* 10-arg form. Scales are ints (0x1000 = 1.0). Unnamed: a named parameter renumbers @NNN in every includer. */
    static void Render(bool, OamAttr *, int, int, int, int, int, int, int, int);
    /* 8-arg form. Scale and rotation are plain ints. Unnamed: a named parameter renumbers @NNN in every includer. */
    static OamAttr *Render(bool, OamAttr *, int, int, int, int, int, int);
    static void RenderSub(OamAttr* data, s32 x, s32 y);
    static void RenderSub(OamAttr* data, s32 x, s32 y, s32 palette, s32 priority);

    /* The staging state Render fills and Load sends to the hardware: the two
       128-entry OAM buffers, the count of entries used in each, and the affine
       slots used in each (LoadAffineParams advances one by 4 per matrix).
       Reset clears them. While subOAMDisabled is set every sprite goes to the
       main buffer and Load sends only that one; EnableSubOAM clears it. */
    static u8 subOAMDisabled;
    static int objCountMain;
    static int curAffineSetMain;
    static int curAffineSetSub;
    static int objCountSub;
    static GXOamAttr bufferMain[];
    static GXOamAttr bufferSub[];

    /* OBJ width and height in pixels: one row of four sizes per shape
       (square, wide, tall). GetObjWidth and GetObjHeight read the byte at
       [shape * 4 + size]. */
    static const unsigned char objWidth[12];
    static const unsigned char objHeight[12];

    /* The sprite tables. Each name is its symbols.txt row. A single sprite
       is an OamAttr; callers pass its address to Render. A multi-entry list
       is an OamAttr array that Render walks until attr3 is 0xffff. A table
       is an array of OamAttr pointers, indexed by digit, character or mode.
       A data member's type is not part of its mangled name. */
    static OamAttr *LIFE_ICONS[];
    static OamAttr *NUMBERS[];
    static OamAttr *VS_YELLOW_NUMBERS[];
    static OamAttr *CONTROLLER_MODE_TEXTS[];
    static OamAttr TOUCH_MODE_TEXT[];
    static OamAttr STANDARD_MODE_TEXT[];
    static OamAttr DUAL_HAND_MODE_TEXT[];
    static OamAttr *MM_PLAYER_ICONS[];
    static OamAttr *MM_VS_PLAYER_ICONS[];
    static OamAttr *MM_VS_PLAYER_ICONS_S[];
    static OamAttr *MM_STAR_MARKERS[];
    static OamAttr *MM_STAR_KEYS[];
    /* HEALTH_METER_0..8, indexed by the health shown. */
    static OamAttr HEALTH_METER_0;
    static OamAttr HEALTH_METER_1;
    static OamAttr HEALTH_METER_2;
    static OamAttr HEALTH_METER_3;
    static OamAttr HEALTH_METER_4;
    static OamAttr HEALTH_METER_5;
    static OamAttr HEALTH_METER_6;
    static OamAttr HEALTH_METER_7;
    static OamAttr HEALTH_METER_8;
    static OamAttr *HEALTH_METERS[];
    /* The minimap cap icons, indexed by the cap's character (0 M, 1 L,
       2 W); dMap_c::Render picks the VS set when gGameMode is 1. */
    static OamAttr *MM_CAP_ICONS[];
    static OamAttr *MM_VS_CAP_ICONS[];
    /* Minimap cap icons for each character. One OamAttr, or a 2- or 3-entry
       list ending in attr3 0xffff. ov001 .data 0x020ab800..0x020ab938. */
    static OamAttr MM_MARIO_ICON;
    static OamAttr MM_MARIO_W_CAP_ICON[];
    static OamAttr MM_MARIO_L_CAP_ICON[];
    static OamAttr MM_MARIO_NO_CAP_ICON[];
    static OamAttr MM_LUIGI_ICON;
    static OamAttr MM_LUIGI_W_CAP_ICON[];
    static OamAttr MM_LUIGI_M_CAP_ICON[];
    static OamAttr MM_LUIGI_NO_CAP_ICON[];
    static OamAttr MM_WARIO_ICON;
    static OamAttr MM_WARIO_NO_CAP_ICON[];
    static OamAttr MM_WARIO_L_CAP_ICON[];
    static OamAttr MM_WARIO_M_CAP_ICON[];
    static OamAttr MM_YOSHI_ICON;
    static OamAttr MM_YOSHI_L_CAP_ICON[];
    static OamAttr MM_YOSHI_M_CAP_ICON[];
    static OamAttr MM_YOSHI_W_CAP_ICON[];
    static OamAttr TIMES;
    static OamAttr COIN;
    static OamAttr POWER_STAR;
    static OamAttr SMALL_STAR_EMPTY;
    static OamAttr TINY_STAR;
    static OamAttr BOUNCING_ARROW[];
    /* The star-select screen's sub-screen sprites (dScStarSel_c::Render). The
       PLAYER_SELECT_ faces draw the d_2d_player_select_<name>_8bit graphics that
       InitResources loads for the same character; the pointers mark the
       highlighted star (down) and the character strip or face (right). */
    static OamAttr PLAYER_SELECT_MARIO[];
    static OamAttr PLAYER_SELECT_LUIGI[];
    static OamAttr PLAYER_SELECT_WARIO[];
    static OamAttr PLAYER_SELECT_YOSHI[];
    static OamAttr POINTER_DOWN;
    static OamAttr POINTER_RIGHT;
    static OamAttr ARROW_POINTING_LEFT;
    static OamAttr ARROW_POINTING_RIGHT;
    static OamAttr SMALL_ARROW_POINTING_LEFT;
    static OamAttr SMALL_ARROW_POINTING_RIGHT;
    static OamAttr PAUSE;
    static OamAttr VS_PAUSE;
    static OamAttr VS_NEW_STAR_APPEARED;
    /* dScStage_c's translations of its banners take the same _FR/_DE/_IT/_ES
       suffixes as VS_TIME's below: GetOwnerLanguage() 2, 3, 4, 5, with the
       unsuffixed sprite as the default. */
    static OamAttr VS_NEW_STAR_APPEARED_FR;
    static OamAttr VS_NEW_STAR_APPEARED_DE;
    static OamAttr VS_NEW_STAR_APPEARED_IT;
    static OamAttr VS_NEW_STAR_APPEARED_ES;
    static OamAttr VS_TIME;
    static OamAttr VS_TIME_UP;
    /* dMeter_c::RenderVsTimer's translations of VS_TIME and VS_TIME_UP,
       picked by GetOwnerLanguage(): 2 French, 3 German, 4 Italian,
       5 Spanish (NitroSDK OS_LANGUAGE_* order). */
    static OamAttr VS_TIME_FR;
    static OamAttr VS_TIME_DE;
    static OamAttr VS_TIME_IT;
    static OamAttr VS_TIME_ES;
    static OamAttr VS_TIME_UP_FR;
    static OamAttr VS_TIME_UP_DE;
    static OamAttr VS_TIME_UP_IT;
    static OamAttr VS_TIME_UP_ES;
    /* The VS start countdown (dScStage_c::RenderVsModeCountdown): GET_THE_STAR
       above VS_RED_NUMBERS[3 - n] while it counts down, then GO.
       dMeter_c::RenderVsTimer draws the same red digits for the last three
       seconds. */
    static OamAttr *VS_RED_NUMBERS[];
    static OamAttr VS_GET_THE_STAR;
    static OamAttr VS_GO;
    static OamAttr VS_GET_THE_STAR_FR;
    static OamAttr VS_GET_THE_STAR_DE;
    static OamAttr VS_GET_THE_STAR_IT;
    static OamAttr VS_GET_THE_STAR_ES;
    static OamAttr VS_GO_FR;
    static OamAttr VS_GO_DE;
    static OamAttr VS_GO_IT;
    static OamAttr VS_GO_ES;
    /* dScStage_c's level-clear banners: CONGRATULATIONS for levels 0xf..0x14,
       HIGH_SCORE for a new record. */
    static OamAttr LC_CONGRATULATIONS;
    static OamAttr LC_HIGH_SCORE;
    static OamAttr LC_CONGRATULATIONS_FR;
    static OamAttr LC_CONGRATULATIONS_DE;
    static OamAttr LC_CONGRATULATIONS_IT;
    static OamAttr LC_CONGRATULATIONS_ES;
    static OamAttr LC_HIGH_SCORE_FR;
    static OamAttr LC_HIGH_SCORE_DE;
    static OamAttr LC_HIGH_SCORE_IT;
    static OamAttr LC_HIGH_SCORE_ES;
    /* One collected silver star in the top-screen HUD row
       (dMeter_c::RenderSilverStars). */
    static OamAttr SILVER_STAR;
    static OamAttr TIME;
    /* dMeter_c::RenderTimeTimer's "TIME" caption for French, Italian and
       Spanish (GetOwnerLanguage() 2, 4, 5). */
    static OamAttr TIME_FR_IT_ES;
    static OamAttr MINUTES;
    /* The seconds mark after the race timer's seconds digits. */
    static OamAttr SECONDS;
    /* One collected red coin in the top-screen HUD row. */
    static OamAttr RED_COIN;
    /* The health meter's background, drawn with HEALTH_METERS[n]. */
    static OamAttr HEALTH_METER_BG;
    /* dMeter_c::RenderHealthMeter's Spanish (GetOwnerLanguage() 5) and
       French/Italian (2, 4) health meters and backgrounds. */
    static OamAttr *HEALTH_METERS_ES[];
    static OamAttr *HEALTH_METERS_FR_IT[];
    static OamAttr HEALTH_METER_BG_ES;
    static OamAttr HEALTH_METER_BG_FR_IT;
    static OamAttr MM_SMALL_STAR;
    static OamAttr MM_ARROW;
    static OamAttr MM_RED_COIN;
    static OamAttr MM_SPIKE_BOMB;
    /* The camera-control buttons, top screen and (S_) sub screen. */
    static OamAttr CAM_BUTTON_L;
    static OamAttr CAM_BUTTON_L_PRESSED;
    static OamAttr CAM_BUTTON_R;
    static OamAttr CAM_BUTTON_R_PRESSED;
    static OamAttr S_CAM_BUTTON_L;
    static OamAttr S_CAM_BUTTON_L_PRESSED;
    static OamAttr S_CAM_BUTTON_R;
    static OamAttr S_CAM_BUTTON_R_PRESSED;
    static OamAttr CAM_ZOOM_BUTTON;
    static OamAttr CAM_ZOOM_BUTTON_PRESSED;
    static OamAttr S_CAM_ZOOM_BUTTON;
    static OamAttr S_CAM_ZOOM_BUTTON_PRESSED;
#endif
};

#endif
