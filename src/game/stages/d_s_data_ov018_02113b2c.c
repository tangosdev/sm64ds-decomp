#include "types.h"

typedef struct {
    u32 f000;
    void *f004;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
    void *f018;
} Lay1;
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
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov018_02113b2c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTV15daObjIceBoard_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov018_02113b50;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI15daObjIceBoard_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN15daObjIceBoard_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN15daObjIceBoard_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN15daObjIceBoard_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c14BeforeBehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13AfterBehaviorEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN15daObjIceBoard_c6RenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c12BeforeRenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c11AfterRenderEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c16OnPendingDestroyEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c9Virtual34Ejj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c9Virtual38Ejj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c13OnHeapCreatedEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN15daObjIceBoard_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN15daObjIceBoard_cD0Ev[];

Lay0 data_ov018_02113b2c = {
    0x00000000,
    &_ZTI15daObjIceBoard_c[0],
};
Lay1 _ZTV15daObjIceBoard_c = {
    &_ZN15daObjIceBoard_c13InitResourcesEv[0],  &_ZN8dActor_c19BeforeInitResourcesEv[0],
    &_ZN8dActor_c18AfterInitResourcesEj[0],     &_ZN15daObjIceBoard_c16CleanupResourcesEv[0],
    &_ZN8dActor_c22BeforeCleanupResourcesEv[0], &_ZN8dActor_c21AfterCleanupResourcesEj[0],
    &_ZN15daObjIceBoard_c8BehaviorEv[0],
};
Lay2 data_ov018_02113b50 = {
    &_ZN8dActor_c14BeforeBehaviorEv[0], &_ZN8dActor_c13AfterBehaviorEj[0],
    &_ZN15daObjIceBoard_c6RenderEv[0],  &_ZN8dActor_c12BeforeRenderEv[0],
    &_ZN8dActor_c11AfterRenderEj[0],    &_ZN7fBase_c16OnPendingDestroyEv[0],
    &_ZN7fBase_c9Virtual34Ejj[0],       &_ZN7fBase_c9Virtual38Ejj[0],
    &_ZN7fBase_c13OnHeapCreatedEv[0],   &_ZN15daObjIceBoard_cD1Ev[0],
    &_ZN15daObjIceBoard_cD0Ev[0],
};
