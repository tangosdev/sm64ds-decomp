//cpp
#include "Ov007MenuState.h"
#include "Ov007Work.h"
#include "Ov007Item.h"

extern void MessageWindow_Update(void);
extern "C" void MenuState_Update(Ov007MenuState *state);
extern void MenuState_Init(Ov007MenuState *state, int initialState);
extern void func_ov007_020b066c(void);
extern "C" void func_ov007_020af0e4(void);
extern "C" void func_ov007_020af1f4(void);
extern void func_ov007_020aef84(void);
extern "C" void FileSelect_Enter(void);
extern "C" void func_ov007_020b0340(void);
extern "C" void Pad_ClearFrameCounts(struct Ov007Pad *pad);
extern "C" void func_ov007_020b0548(void);
extern "C" void func_ov007_020b0358(void);
extern void func_ov007_020aefb4(void);
extern "C" void func_ov007_020af12c(void);
extern "C" void func_ov007_020aef78(void);
extern "C" void FileSelect_Update(void);
extern "C" void func_ov007_020b0324(void);
extern void ItemView_Update(struct Ov007ItemView *view);
extern "C" void ItemNode_Update(struct Ov007ItemNode *self);
extern void LayerSlot_Update(struct Ov007LayerSlot *slot);

void Work_Update(void) {
    Ov007Work *g = gMenuWork;
    Ov007MenuState *r6 = g->states[0];
    Ov007MenuState *r5 = g->states[1];
    int i;

    for (i = 0; i < 24; i++) {
        gMenuWork->itemViews[i]->ItemView_HandleTouch(gMenuWork->touch);
    }

    MessageWindow_Update();
    MenuState_Update(r6);

    if (r6->stateTicks == 0) {
        MenuState_Init(r5, 0);
        switch (r6->currentState) {
        case 0: func_ov007_020b066c(); break;
        case 2: func_ov007_020af0e4(); break;
        case 3: func_ov007_020af1f4(); break;
        case 4: func_ov007_020aef84(); break;
        case 5:
            FileSelect_Enter();
            break;
        case 6: func_ov007_020b0340(); break;
        }
    }

    MenuState_Update(r5);

    if (r6->stateTicks == 0 || r5->stateTicks == 0) {
        Pad_ClearFrameCounts(gMenuWork->pad);
    }

    switch (r6->currentState) {
    case 0: func_ov007_020b0548(); break;
    case 1: func_ov007_020b0358(); break;
    case 2: func_ov007_020aefb4(); break;
    case 3: func_ov007_020af12c(); break;
    case 4: func_ov007_020aef78(); break;
    case 5:
        FileSelect_Update();
        break;
    case 6: func_ov007_020b0324(); break;
    }

    MenuState_Update(gMenuWork->states[2]);

    gMenuWork->chosenItemId = -1;
    for (i = 0; i < 24; i++) {
        ItemView_Update(gMenuWork->itemViews[i]);
    }
    for (i = 0; i < 9; i++) {
        ItemNode_Update(gMenuWork->itemNodes[i]);
    }
    for (i = 0; i < 8; i++) {
        LayerSlot_Update(gMenuWork->layerSlots[i]);
    }
}
