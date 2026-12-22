#ifndef OV007_WORK_H
#define OV007_WORK_H

#include "types.h"

/* Reconstructed names and layout, not an original class identity.
 *
 * ov007's work block: Work_Create allocates it,
 * MenuMem_Alloc(data_ov007_02102dc4, 0x188), data_ov007_02102dc4 being
 * the heap-name string "global data", and stores it in
 * gMenuWork; Work_Destroy frees it with MenuMem_Free.
 * Each field below was named by the files that use it; where they agreed on
 * a name but not a type, the typed pointer is the one kept. Words no file
 * names stay padding. */
typedef struct Ov007Work {
    /* Menu_Draw adds one per drawn frame */
    int frameCount; /* 0x000 */
    /* MenuState_Create; Work_Destroy frees them with MenuState_Destroy */
    struct Ov007MenuState *states[3]; /* 0x004 */
    /* the choice Work_MakeChoice was last given; Work_UpdateDataLossDialog
     * replays it once the state-9 window closes */
    int pendingChoice; /* 0x010 */
    /* func_ov007_020b0548 sets it in main state 7, func_ov007_020b1604 and
     * Work_Reset clear it; while it is set Menu_Update
     * returns pendingChoice and Menu_Destroy turns both screens white at once,
     * except for choices 0xa and 0xb */
    int choiceReady; /* 0x014 */
    /* Menu_UpdateDisplay starts a display capture (MenuGfx_StartCapture
     * writes DISPCAPCNT) while it is set, and clears it */
    int pendingCapture; /* 0x018 */
    /* Menu_UpdateDisplay hands it to MenuGfx_SetBgMode and clears it */
    int pendingBgMode; /* 0x01c */
    /* func_ov007_020b1718 runs mode 1 after a stylus tap, mode 0 after a button */
    int transitionMode; /* 0x020 */
    /* medium confidence: the preset Work_SetCameraPreset last applied */
    int cameraPreset; /* 0x024 */
    /* the 0x3c-byte record func_ov007_020b6a84 allocates */
    struct Ov007Settings *settings; /* 0x028 */
    /* Ov007MenuHooks::CreateMenu takes it from its caller's argument record:
     * dScDSMT_c's command dispatcher func_ov007_020cc600. Commands 1-3 set
     * the sound mode, 4/5 the backlight, 8-10 erase a save file, 11-16 copy
     * one, 17-19 change or stop the music, 0x14/0x15 read the save files /
     * minigame data, 0x16 erases the files not in use, 0x17 saves the
     * minigame data; it returns 1 when a save read or copy failed */
    int (*callback)(int id); /* 0x02c */
    /* both built by Camera_Create; Work_LoadCamera loads [0] into
     * the hardware projection and computes [1] into its own matrices */
    struct Ov007Camera *cameras[2]; /* 0x030 */
    /* Light_Create(0/1); Light_Load writes them to
     * LIGHT_VECTOR / LIGHT_COLOR */
    struct Ov007Light *lights[2]; /* 0x038 */
    /* Work_FadePalette requests palette n on it and blends over its stateTicks */
    struct Ov007MenuState *paletteState; /* 0x040 */
    /* Work_CreatePalettes allocates them with PaletteBuf_Create and chains
     * them; Work_FadePalette blends palettes through them;
     * Work_Destroy releases them with PaletteBuf_Destroy */
    struct Ov007PaletteBuf *paletteBufs[3]; /* 0x044 */
    /* Touch_Create's 0x44-byte touch-panel record, updated by
     * Touch_Update */
    struct Ov007Touch *touch; /* 0x050 */
    struct Ov007Pad *pad;     /* 0x054 */
    /* medium confidence: the tapped slot and its target, -1 = none;
     * FileSelect_UpdateCopy indexes data_ov007_020ccc20[selectedSlot][targetSlot] */
    int selectedSlot; /* 0x058 */
    int targetSlot;   /* 0x05c */
    /* FileSelect_UpdateRecords passes it as MenuText_DrawRecordBoard's `alt`:
     * the record board's second heading is 0x1f62 when it is set, else 0x1f58.
     * FileSelect_ResetChoice zeroes it; no ov007 writer sets it. */
    int recordBoardAlt; /* 0x060 */
    /* bound as tweens[i]->out (func_ov007_020b6a84) */
    int tweenOut[2];              /* 0x064 */
    struct Ov007Tween *tweens[2]; /* 0x06c: Tween_Create */
    struct Ov007Display *display; /* 0x074: Display_Create's record */
    /* Work_CreateTextures builds them from the BMD textures */
    void *textures[11]; /* 0x078 */
    /* Work_CreateDisplay, one per ItemNode_Create */
    struct Ov007ItemNode *itemNodes[9]; /* 0x0a4 */
    /* Work_CreateDisplay stores LayerSlot_Create(i, ...) for i = 0..7 */
    struct Ov007LayerSlot *layerSlots[8]; /* 0x0c8 */
    /* func_ov007_020b6a84 clears it and FigureScene_Create sets it once the
     * model and screen sprites are built; Figure_GetActive picks no
     * figure while it is 0 */
    int modelReady; /* 0x0e8 */
    /* 0 or 1: which of figure / altFigure is shown (Figure_GetActive
     * returns altFigure when it is 1); copied from nextFigureIndex */
    int figureIndex; /* 0x0ec */
    /* seeded by Ov007MenuHooks::CreateMenu from its flags' bit 0, toggled by
     * func_ov007_020b066c */
    int nextFigureIndex;      /* 0x0f0 */
    struct Ov007Model *model; /* 0x0f4: FigureScene_Create stores FigureScene_LoadModel's */
    /* Q12; FigureScene_Draw scales the model from 1/16 at 0 to 1 at
     * 0x1000; func_ov007_020b1b74 drives it past 0x1000 */
    int modelGrowth; /* 0x0f8 */
    /* per figureIndex: which of three portrait drawings PickerScene_LoadPortrait
     * strokes next (it steps 0, 1, 2, 0); seeded by Ov007MenuHooks::CreateMenu */
    u8 strokeStage[2]; /* 0x0fc */
    u8 pad_0fe[2];
    struct Ov007Figure *figure;    /* 0x100: Figure_Create */
    struct Ov007Figure *altFigure; /* 0x104 */
    /* the three full-screen quads FigureScene_Create builds: [0] a
     * corner-colour fill, [1] textured, [2] plain white */
    struct Ov007Sprite *screenSprites[3]; /* 0x108 */
    /* Work_CreateItemViews, one per func_ov007_020b4c04 */
    struct Ov007ItemView *itemViews[0x18]; /* 0x114 */
    /* medium confidence: func_ov007_020b42d8 builds them; ItemView_DrawNumber
     * draws a number with them */
    struct Ov007Sprite *numberSprites[3]; /* 0x174 */
    /* the id of the item chosen this frame, -1 = none */
    int chosenItemId; /* 0x180 */
    /* Work_Create clears this word after allocating; nothing in
     * ov007 reads it, so it stays unnamed */
    int pad_184; /* 0x184 */
} Ov007Work;

typedef char Ov007Work_size_must_be_0x188[sizeof(Ov007Work) == 0x188 ? 1 : -1];

/* The work block itself (Work_Create stores it, Work_Destroy
 * frees and clears it). The ROM gives the global no name. */
extern Ov007Work *gMenuWork;

#endif
