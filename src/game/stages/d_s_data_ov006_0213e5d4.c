#include "types.h"

typedef struct {
    void *f000;
    void *f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTVN12dScMgSlot1_c9betIcon_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN12dScMgSlot1_c9betIcon_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN12dScMgSlot1_c9betIcon_c6RenderEv[];

Lay0 _ZTVN12dScMgSlot1_c9betIcon_cE = {
    &_ZN12dScMgSlot1_c9betIcon_c8BehaviorEv[0],
    &_ZN12dScMgSlot1_c9betIcon_c6RenderEv[0],
};
