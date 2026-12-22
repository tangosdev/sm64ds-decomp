//cpp
/* unit020b6eb4 -- ov007 unit 0x020b6eb4..0x020b72a0: 5 functions, .text only.
 *
 * The title menu's entry points. ov007 is the title and file-select menu
 * program that dScDSMT_c hosts; outside dScDSMT_c it has no ROM RTTI or
 * vtable, so no class name is claimed and the file keeps the unit<addr>
 * name.
 *
 * What the code does. These are the five functions dScDSMT_c calls into the
 * menu through. func_ov007_020b7138 brings the menu up: it installs the
 * caller's memory and file hooks, builds every module and seeds the work
 * block from the caller's boot flags. Menu_Update runs one frame of
 * input and menu logic and returns the choice once one is made;
 * func_ov007_020b7040 runs the frame's drawing; Menu_UpdateDisplay runs the
 * frame's display work (the screen fade, a queued display capture or
 * background mode) under a saved divider and square-root context; func_ov007_020b6f4c fades
 * out, tears every module down and returns the flags to hand back.
 * sFrameReady is cleared as the bring-up, the frame's logic and the
 * teardown start, and set once the bring-up or the frame's drawing is done;
 * Menu_UpdateDisplay does nothing until it is set.
 *
 * Edges: the bss word 0x02103430 is referenced by these five functions and
 * nothing else in the overlay, and the range is the one build/tu_map.json
 * cuts between its unattributed ov007 units 0x020ad660..0x020b6eb4 and
 * 0x020b72a0..0x020cc028. The previous function, func_ov007_020b6d40, is one
 * of the init dispatcher's builders; the next, Display_Upload, is the
 * display hook Menu_UpdateDisplay calls.
 *
 * Emission order: mwccarm 2004/b56 emits one .text section per function in
 * the reverse of source order, so the highest-address function is written
 * first here and the functions come out in ROM order.
 *
 * Menu_Update and Menu_UpdateDisplay are coined from their bodies; the
 * other three entry points keep their address names while
 * include/decl_common.h, which declares them, is held by another branch.
 * The callee names (Work_Create, MenuGfx_*, MenuSound_*, ScreenFade_*,
 * Display_*, Pad_Update) are coined from their bodies; ov007 records no
 * names.
 */
#include "types.h"
#include "nitro/gx/g2.h"
#include "Ov007Work.h"
#include "Ov007Display.h"
#include "Ov007Settings.h"
#include "Ov007Touch.h"
#include "nitro/cp/context.h"
#include "nitro/hw/registers.h"
#include "nitro/gx/gx.h"
#include "Ov007MenuMem.h"

/* set once the bring-up or a frame's drawing is done; cleared as the
 * bring-up, the frame's logic and the teardown start */
int sFrameReady;

void func_02045d9c(void);
extern void Work_Update(void);
extern void Cursor_Update(TPData *sample);
extern void Cursor_Destroy(void);
extern void Cursor_Create(void);
extern void MenuFile_ReleaseAll(void);
extern void MenuFile_Init(int a, int b);
extern "C" void Work_Reset(void);
extern "C" void Work_Destroy(void);
extern "C" void Work_Create(void);
extern void MenuGfx_Init3D(void);
extern "C" void Display_Upload(void);
extern void MenuEffect_Destroy(void);
extern void MenuEffect_Create(void);
extern void MessageWindow_Destroy(void);
extern void MessageWindow_Create(int a0, int a1, int a2);
extern void Display_DrawOam(Ov007Display *d);
extern void Work_Draw3D(void);
extern void MenuGfx_StartCapture(void);
extern void MenuGfx_InitSubEngine(void);
extern void MenuGfx_InitMainEngine(void);
extern void MenuGfx_SetBgMode(int mode);
extern void MenuGfx_ResetVram(void);
extern int *MenuSound_UpdateLoops(void);
extern void MenuSound_Destroy(void);
extern void MenuSound_Create(void);
extern void ParticleSprites_Destroy(void);
extern void ParticleSprites_Create(void);
extern void ScreenFade_Update(void);
extern void ScreenFade_Destroy(void);
extern void ScreenFade_Create(void);
extern "C" void Touch_Update(Ov007Touch *touch, TPData *sample);
extern "C" void Pad_Update(struct Ov007Pad *pad, void *src);
extern void func_ov007_020c3bc8(void);

int Ov007MenuHooks::func_ov007_020b7138(Ov007BootArgs *bootArgs) {
    int flags;

    sFrameReady = 0;
    MenuGfx_Init3D();
    MenuMem_SetAllocHook(this->alloc);
    MenuMem_SetFreeHook(this->free);
    MenuMem_SetMaxAllocSizeHook(this->query);
    func_ov007_020c3bc8();
    MenuFile_Init(this->fileLoad, this->fileRelease);
    MenuGfx_ResetVram();
    MenuGfx_InitMainEngine();
    MenuGfx_InitSubEngine();
    MenuGfx_SetBgMode(1);
    func_02045d9c();
    G2_SetBlendBrightness(0x3f, -16);
    G2S_SetBlendBrightness(0x3f, -16);
    GX_SetVisiblePlane(0);
    GXS_SetVisiblePlane(0);
    GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
    Work_Create();
    gMenuWork->settings->bootArgs = bootArgs;
    gMenuWork->callback = this->callback;
    Cursor_Create();
    MenuSound_Create();
    MessageWindow_Create((int)gMenuWork->cameras[1], (int)gMenuWork->textures[10],
                         gMenuWork->settings->language);
    MenuEffect_Create();
    ScreenFade_Create();
    ParticleSprites_Create();
    Work_Reset();
    flags = bootArgs->bootFlags;
    gMenuWork->nextFigureIndex = flags & 1;
    gMenuWork->strokeStage[0] = (flags & 6) >> 1;
    gMenuWork->strokeStage[1] = (flags & 0x18) >> 3;
    sFrameReady = 1;
    return 1;
}

int Menu_Update(u16 x, u16 y, u16 touch, u16 validity, int keys) {
    TPData sample;
    int choice = 0;

    sFrameReady = 0;
    Pad_Update(gMenuWork->pad, &keys);
    sample.x = x;
    sample.y = y;
    sample.touch = touch;
    sample.validity = validity;
    Cursor_Update(&sample);
    Touch_Update(gMenuWork->touch, &sample);
    MenuSound_UpdateLoops();
    Work_Update();
    if (gMenuWork->choiceReady != 0 || gMenuWork->pendingChoice == 1)
        choice = gMenuWork->pendingChoice;
    return choice;
}

extern "C" int func_ov007_020b7040(void) {
    Work_Draw3D();
    Display_DrawOam(gMenuWork->display);
    gMenuWork->frameCount++;
    sFrameReady = 1;
    return 1;
}

int func_ov007_020b6f4c(void) {
    Ov007Work *work = gMenuWork;
    int flags = work->nextFigureIndex;
    unsigned int strokeBits = (work->strokeStage[0] << 1) | (work->strokeStage[1] << 3);

    sFrameReady = 0;
    flags |= strokeBits;
    if (work->pendingChoice != 0xa && work->pendingChoice != 0xb && work->choiceReady != 0) {
        G2_SetBlendBrightness(0x3f, 16);
        G2S_SetBlendBrightness(0x3f, 16);
        GX_SetVisiblePlane(0);
        GXS_SetVisiblePlane(0);
    } else {
        G2_SetBlendBrightness(0x20, -16);
        G2S_SetBlendBrightness(0x20, -16);
    }
    Work_Destroy();
    Cursor_Destroy();
    MenuEffect_Destroy();
    MenuSound_Destroy();
    MessageWindow_Destroy();
    ScreenFade_Destroy();
    ParticleSprites_Destroy();
    MenuFile_ReleaseAll();
    return flags;
}

int Menu_UpdateDisplay(void) {
    CPContext cpContext;
    if (sFrameReady != 0) {
        CP_SaveContext(&cpContext);
        ScreenFade_Update();
        if (gMenuWork->pendingCapture != 0) {
            MenuGfx_StartCapture();
            gMenuWork->pendingCapture = 0;
        }
        if (gMenuWork->pendingBgMode != 0) {
            MenuGfx_SetBgMode(gMenuWork->pendingBgMode);
            gMenuWork->pendingBgMode = 0;
        }
        Display_Upload();
        CPi_RestoreContext(&cpContext);
    }
    return 1;
}
