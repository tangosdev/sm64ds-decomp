#include "Ov007Picker.h"

extern void func_ov007_020c28ac(void* a);

/* Resets the picker: when flag is set frees every group slot
 * (Picker_FreeGroup), then clears the path and both counts. */
void Picker_ClearStrokes(Ov007Picker *picker, int flag) {
    if (flag != 0) {
        int i;
        for (i = 0; i < picker->maxGroups; i++) {
            Picker_FreeGroup(picker, i);
        }
    }
    func_ov007_020c28ac(picker->path);
    picker->groupCount = 0;
    picker->totalPoints = 0;
}
