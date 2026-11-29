#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
} Lay1;
typedef struct {
    u32 w[4];
} Lay2;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    void *f010;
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
    void *f030;
    void *f034;
    void *f038;
    void *f03c;
    void *f040;
    void *f044;
    void *f048;
    void *f04c;
    void *f050;
    void *f054;
    void *f058;
    void *f05c;
    void *f060;
    void *f064;
} Lay4;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI13daObjTtFuta_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 g_profile_TT_FUTA;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTS13daObjTtFuta_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov033_02112368;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 _ZTV13daObjTtFuta_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z23daObjTtFuta_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN13daObjTtFuta_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN13daObjTtFuta_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN13daObjTtFuta_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c14BeforeBehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13AfterBehaviorEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN13daObjTtFuta_c6RenderEv[];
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
extern u8 _ZN13daObjTtFuta_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN13daObjTtFuta_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13OnYoshiTryEatEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13OnTurnIntoEggER7daPly_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c9Virtual50Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN13daObjTtFuta_c15OnGroundPoundedER8dActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c11OnAttacked1ERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c11OnAttacked2ERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c8OnKickedERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c8OnPushedERS_[];

Lay0 _ZTI13daObjTtFuta_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS13daObjTtFuta_c,
    &_ZTI10dBgActor_c[0],
};
Lay1 g_profile_TT_FUTA = {
    &_Z23daObjTtFuta_c_classInitv[0],
    0x010a0068,
    0x00000002,
    0x00000000,
};
Lay2 _ZTS13daObjTtFuta_c = {{
    0x61643331,
    0x546a624f,
    0x74754674,
    0x00635f61,
}};
Lay3 data_ov033_02112368 = {
    0x00200000, 0x01000000, 0x00000000, 0x00000000, &_ZTI13daObjTtFuta_c,
};
Lay4 _ZTV13daObjTtFuta_c = {
    &_ZN13daObjTtFuta_c13InitResourcesEv[0],
    &_ZN8dActor_c19BeforeInitResourcesEv[0],
    &_ZN8dActor_c18AfterInitResourcesEj[0],
    &_ZN13daObjTtFuta_c16CleanupResourcesEv[0],
    &_ZN8dActor_c22BeforeCleanupResourcesEv[0],
    &_ZN8dActor_c21AfterCleanupResourcesEj[0],
    &_ZN13daObjTtFuta_c8BehaviorEv[0],
    &_ZN8dActor_c14BeforeBehaviorEv[0],
    &_ZN8dActor_c13AfterBehaviorEj[0],
    &_ZN13daObjTtFuta_c6RenderEv[0],
    &_ZN8dActor_c12BeforeRenderEv[0],
    &_ZN8dActor_c11AfterRenderEj[0],
    &_ZN7fBase_c16OnPendingDestroyEv[0],
    &_ZN7fBase_c9Virtual34Ejj[0],
    &_ZN7fBase_c9Virtual38Ejj[0],
    &_ZN7fBase_c13OnHeapCreatedEv[0],
    &_ZN13daObjTtFuta_cD1Ev[0],
    &_ZN13daObjTtFuta_cD0Ev[0],
    &_ZN8dActor_c13OnYoshiTryEatEv[0],
    &_ZN8dActor_c13OnTurnIntoEggER7daPly_c[0],
    &_ZN8dActor_c9Virtual50Ev[0],
    &_ZN13daObjTtFuta_c15OnGroundPoundedER8dActor_c[0],
    &_ZN8dActor_c11OnAttacked1ERS_[0],
    &_ZN8dActor_c11OnAttacked2ERS_[0],
    &_ZN8dActor_c8OnKickedERS_[0],
    &_ZN8dActor_c8OnPushedERS_[0],
};
