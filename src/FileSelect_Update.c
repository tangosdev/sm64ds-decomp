#include "Ov007MenuState.h"
#include "Ov007Work.h"

extern void func_ov007_020b01f4(void);
extern void func_ov007_020b01a4(void);
extern void FileSelect_UpdateRecords(void);
extern void FileSelect_UpdateCopy(void);
extern void FileSelect_UpdateErase(void);
extern void func_ov007_020af4dc(void);
extern void MeshScene_Update(void);

/* Runs the handler for states[1]'s current state; state 12 just marks the
 * choice ready. Then MeshScene_Update. */
void FileSelect_Update(void) {
    Ov007Work *w = gMenuWork;
    short state = w->states[1]->currentState;

    switch (state) {
    case 0:
        func_ov007_020b01f4();
        break;
    case 1:
        func_ov007_020b01a4();
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        FileSelect_UpdateRecords();
        break;
    case 7:
    case 8:
        FileSelect_UpdateCopy();
        break;
    case 9:
    case 10:
        FileSelect_UpdateErase();
        break;
    case 11:
        func_ov007_020af4dc();
        break;
    case 12:
        w->choiceReady = 1;
        break;
    }
    MeshScene_Update();
}
