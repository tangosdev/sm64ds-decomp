#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov029_021140ec;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjWc_Mizu_c8BehaviorEv[];

Lay0 data_ov029_021140ec = {
    &_ZN8dActor_c22BeforeCleanupResourcesEv[0],
    &_ZN8dActor_c21AfterCleanupResourcesEj[0],
    &_ZN14daObjWc_Mizu_c8BehaviorEv[0],
};
