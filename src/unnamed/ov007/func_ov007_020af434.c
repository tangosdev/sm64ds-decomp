#include "Ov007Work.h"
#include "Ov007Display.h"

extern void FigureScene_Destroy(void);
extern void MenuEffect_RemoveAllSystems(void);
extern void Display_LoadScreenSet(int i);
extern void Display_ShowLayerSet(int i);
extern void func_ov007_020bd1c0(int i);
extern void RequestScreenFade(int kind, int flags, void (*onEnd)(void));
extern void Settings_CountStars(void);
extern void InputLock_Clear(int i);

void func_ov007_020af434(void) {
    Ov007BgLayer **layers;
    Ov007BgLayer *a;
    gMenuWork->callback(0x12);
    FigureScene_Destroy();
    MenuEffect_RemoveAllSystems();
    Display_LoadScreenSet(3);
    Display_ShowLayerSet(3);
    func_ov007_020bd1c0(2);
    RequestScreenFade(1, 2, 0);
    Settings_CountStars();
    layers = gMenuWork->display->bgLayers;
    a = layers[6];
    a->scrollX = 0;
    a->scrollY = 0;
    a->fineScrollY = 0;
    a->fineScrollX = a->fineScrollY;
    a = layers[7];
    a->scrollX = 0;
    a->scrollY = 0;
    a->fineScrollY = 0;
    a->fineScrollX = a->fineScrollY;
    InputLock_Clear(0);
}
