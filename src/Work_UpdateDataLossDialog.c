#include "types.h"
#include "Ov007MenuState.h"
#include "Ov007Touch.h"
#include "Ov007Work.h"
#include "Ov007Settings.h"
#include "Ov007LayerSlot.h"
#include "Ov007Pad.h"

extern void BgLayer_ScrollTo(struct Ov007BgLayer *layer, int x, int y, u16 tile);
extern void MessageWindow_Open(int kind);
extern void FigureScene_StartAnim(int anim, int startFrame, int fadeFrames);
extern void InputLock_Set(int i);
extern int MessageWindow_IsShown(void);
extern int func_ov007_020bdeb0(int a);
extern void MessageWindow_Close(void);
extern int MessageWindow_IsActive(void);
extern void Work_MakeChoice(int a);

/* Main state 9: on its first tick rebuilds layer slot 6's screen, opens the
 * settings' dialog window (MessageWindow_Open) and starts
 * FigureScene_StartAnim(2, 0, 8). Once MessageWindow_IsShown reports it, a new
 * key press or a fresh tap answers it: a set filesFailed (only for pending
 * choice 9) / minigamesFailed is replaced with what the owner's commands
 * 0x16 (erase the files not in use) / 0x17 (save the minigame data) return,
 * and MessageWindow_Close runs; once MessageWindow_IsActive reads 0 it
 * replays the pending choice (Work_MakeChoice). */
void Work_UpdateDataLossDialog(void) {
    if (gMenuWork->states[1]->stateTicks == 0) {
        BgLayer_ScrollTo(gMenuWork->layerSlots[6]->layer, 0, 0, 0);
        MessageWindow_Open(gMenuWork->settings->dialogKind);
        FigureScene_StartAnim(2, 0, 8);
        InputLock_Set(0);
    }

    switch (gMenuWork->states[1]->stateWork) {
    case 0:
        if (MessageWindow_IsShown() == 0)
            return;
        {
            Ov007Pad *pad = gMenuWork->pad;
            if ((pad->keys & ~pad->prevKeys) == 0) {
                Ov007Touch *touch = gMenuWork->touch;
                if (touch->cur.touch == 0)
                    return;
                if (touch->prev.touch != 0)
                    return;
                if (touch->releasedFrames < 1)
                    return;
            }
        }
        {
            Ov007Settings *settings = gMenuWork->settings;
            int filesFailed = (settings->filesFailed == 1);
            int minigamesFailed = (settings->minigamesFailed == 1);
            func_ov007_020bdeb0(0xc);
            if (filesFailed) {
                if (gMenuWork->pendingChoice == 9) {
                    int v = gMenuWork->callback(0x16);
                    gMenuWork->settings->filesFailed = v;
                }
            }
            if (minigamesFailed) {
                int v = gMenuWork->callback(0x17);
                gMenuWork->settings->minigamesFailed = v;
            }
            MessageWindow_Close();
            gMenuWork->states[1]->stateWork = 1;
        }
        return;
    case 1:
        if (MessageWindow_IsActive() != 0)
            return;
        Work_MakeChoice(gMenuWork->pendingChoice);
        return;
    }
}
