//cpp
#include "nitro/gx/g3x.h"
#include "Ov007MenuState.h"
#include "Ov007Work.h"
#include "Ov007Settings.h"
#include "Ov007Camera.h"

extern "C" void PaletteBuf_SetToonTable(struct Ov007PaletteBuf *buf);
extern void Work_LoadCamera(int a);
extern void PickerScene_DrawSprites(struct Ov007Camera *camera);
extern void ItemView_DrawNumber(struct Ov007ItemView *view, int number);
extern "C" void FigureScene_DrawScreenSprites(void);
extern int MessageWindow_GetKind(void);
extern void MessageWindow_Draw(void);
extern void ItemView_Draw(struct Ov007ItemView *view, struct Ov007Camera *camera);
extern void Cursor_Draw(void);
extern "C" void Light_UpdateDirection(struct Ov007Light *light);
extern "C" void Light_Load(struct Ov007Light *light);
extern void PickerScene_UpdateDisplay(void);
extern void MeshScene_Draw(void);
extern void MenuEffect_UpdateAndDraw(Matrix4x3 *viewMatrix, int update);
extern void FigureScene_Draw(void);
extern void ScreenFade_Draw(struct Ov007Camera *camera);

/* The menu's per-frame 3D draw. FigureScene_DrawScreenSprites and the model / figure
 * draw (FigureScene_Draw) run only in main state 0, and in state 1 while
 * states[1] is in state 0. Per main state it also runs the picker's draws
 * (state 1 once states[1] reaches 2; states 2..4), or in state 5 draws the
 * three slot totals on item views 0xe..0x10; light 1 is set only in state
 * 0. */
void Work_Draw3D(void) {
    Ov007MenuState *s0;
    Ov007MenuState *s1;
    int i;
    int j;
    int drawModel = 1;
    s0 = gMenuWork->states[0];
    s1 = gMenuWork->states[1];
    if (s0->currentState != 0 && (s0->currentState != 1 || s1->currentState != 0)) {
        drawModel = 0;
    }
    PaletteBuf_SetToonTable(gMenuWork->paletteBufs[0]);
    G3X_Reset();
    G3X_ResetMtxStack();
    G3X_SetClearColor(0x7fff, 0, 0x7fff, 0x3f, true);
    Work_LoadCamera(1);
    switch (s0->currentState) {
    case 0:
        break;
    case 1:
        if (s1->currentState == 2) {
            PickerScene_DrawSprites(gMenuWork->cameras[1]);
        }
        break;
    case 2:
    case 3:
    case 4:
        PickerScene_DrawSprites(gMenuWork->cameras[1]);
        break;
    case 5:
        for (i = 0xe; i <= 0x10; i++) {
            s16 *total = &gMenuWork->settings->starCounts[i - 0xe];
            ItemView_DrawNumber(gMenuWork->itemViews[i], *total);
        }
        break;
    case 6:
        break;
    }

    if (drawModel != 0) {
        FigureScene_DrawScreenSprites();
    }
    if (MessageWindow_GetKind() != 0) {
        MessageWindow_Draw();
    }
    for (j = 0; j < 24; j++) {
        ItemView_Draw(gMenuWork->itemViews[j], gMenuWork->cameras[1]);
    }

    Cursor_Draw();
    Work_LoadCamera(0);
    Light_UpdateDirection(gMenuWork->lights[0]);
    Light_Load(gMenuWork->lights[0]);
    switch (s0->currentState) {
    case 0:
        Light_UpdateDirection(gMenuWork->lights[1]);
        Light_Load(gMenuWork->lights[1]);
        break;
    case 1:
        if (s1->currentState == 2) {
            PickerScene_UpdateDisplay();
        }
        break;
    case 2:
    case 3:
    case 4:
        PickerScene_UpdateDisplay();
        break;
    case 5:
        MeshScene_Draw();
        break;
    case 6:
        break;
    }

    MenuEffect_UpdateAndDraw(&gMenuWork->cameras[0]->viewMatrix, 1);
    if (drawModel != 0) {
        FigureScene_Draw();
    }
    ScreenFade_Draw(gMenuWork->cameras[0]);
}
