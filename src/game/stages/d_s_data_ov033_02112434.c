#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 f000;
    void *f004;
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay2;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
} Lay3;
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
    void *f02c;
} Lay4;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov033_02112434;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov033_02112438;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTV14daObjTtWater_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov033_0211244c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov033_02112464;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI14daObjTtWater_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjTtWater_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjTtWater_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjTtWater_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c14BeforeBehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13AfterBehaviorEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjTtWater_c6RenderEv[];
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
extern u8 _ZN14daObjTtWater_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjTtWater_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13OnYoshiTryEatEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13OnTurnIntoEggER7daPly_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c9Virtual50Ev[];

Lay0 data_ov033_02112434 = {{
    0x00640000,
}};
Lay1 data_ov033_02112438 = {
    0x00000000,
    &_ZTI14daObjTtWater_c[0],
};
Lay2 _ZTV14daObjTtWater_c = {
    &_ZN14daObjTtWater_c13InitResourcesEv[0],
    &_ZN8dActor_c19BeforeInitResourcesEv[0],
    &_ZN8dActor_c18AfterInitResourcesEj[0],
};
Lay3 data_ov033_0211244c = {
    &_ZN14daObjTtWater_c16CleanupResourcesEv[0], &_ZN8dActor_c22BeforeCleanupResourcesEv[0],
    &_ZN8dActor_c21AfterCleanupResourcesEj[0],   &_ZN14daObjTtWater_c8BehaviorEv[0],
    &_ZN8dActor_c14BeforeBehaviorEv[0],          &_ZN8dActor_c13AfterBehaviorEj[0],
};
Lay4 data_ov033_02112464 = {
    &_ZN14daObjTtWater_c6RenderEv[0],
    &_ZN8dActor_c12BeforeRenderEv[0],
    &_ZN8dActor_c11AfterRenderEj[0],
    &_ZN7fBase_c16OnPendingDestroyEv[0],
    &_ZN7fBase_c9Virtual34Ejj[0],
    &_ZN7fBase_c9Virtual38Ejj[0],
    &_ZN7fBase_c13OnHeapCreatedEv[0],
    &_ZN14daObjTtWater_cD1Ev[0],
    &_ZN14daObjTtWater_cD0Ev[0],
    &_ZN8dActor_c13OnYoshiTryEatEv[0],
    &_ZN8dActor_c13OnTurnIntoEggER7daPly_c[0],
    &_ZN8dActor_c9Virtual50Ev[0],
};
