#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
    void *f018;
    void *f01c;
    void *f020;
    void *f024;
    void *f028;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov029_02113f4c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17daObjFloatBoard_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17daObjFloatBoard_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c14BeforeBehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13AfterBehaviorEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17daObjFloatBoard_c6RenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c12BeforeRenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c11AfterRenderEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c16OnPendingDestroyEv[];

Lay0 data_ov029_02113f4c = {
    &_ZN8dActor_c18AfterInitResourcesEj[0],     &_ZN17daObjFloatBoard_c16CleanupResourcesEv[0],
    &_ZN8dActor_c22BeforeCleanupResourcesEv[0], &_ZN8dActor_c21AfterCleanupResourcesEj[0],
    &_ZN17daObjFloatBoard_c8BehaviorEv[0],      &_ZN8dActor_c14BeforeBehaviorEv[0],
    &_ZN8dActor_c13AfterBehaviorEj[0],          &_ZN17daObjFloatBoard_c6RenderEv[0],
    &_ZN8dActor_c12BeforeRenderEv[0],           &_ZN8dActor_c11AfterRenderEj[0],
    &_ZN7fBase_c16OnPendingDestroyEv[0],
};
