#include "types.h"

typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
} Lay0;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    void *f014;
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
} Lay2;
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
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_DP_BROCK;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov025_021138fc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTV14daObjDpBrock_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov025_02113934;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z24daObjDpBrock_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI14daObjDpBrock_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjDpBrock_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjDpBrock_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjDpBrock_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c14BeforeBehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13AfterBehaviorEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjDpBrock_c6RenderEv[];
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
extern u8 _ZN14daObjDpBrock_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjDpBrock_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13OnYoshiTryEatEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13OnTurnIntoEggER7daPly_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c9Virtual50Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c15OnGroundPoundedERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c11OnAttacked1ERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c11OnAttacked2ERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c8OnKickedERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c8OnPushedERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c24OnHitByCannonBlastedCharERS_[];

Lay0 g_profile_DP_BROCK = {
    &_Z24daObjDpBrock_c_classInitv[0],
    0x00f60057,
    0x00000002,
};
Lay1 data_ov025_021138fc = {
    0x000fa000, 0x001f4000, 0x01900000, 0x00c80000, 0x00000000, &_ZTI14daObjDpBrock_c[0],
};
Lay2 _ZTV14daObjDpBrock_c = {
    &_ZN14daObjDpBrock_c13InitResourcesEv[0],   &_ZN8dActor_c19BeforeInitResourcesEv[0],
    &_ZN8dActor_c18AfterInitResourcesEj[0],     &_ZN14daObjDpBrock_c16CleanupResourcesEv[0],
    &_ZN8dActor_c22BeforeCleanupResourcesEv[0], &_ZN8dActor_c21AfterCleanupResourcesEj[0],
    &_ZN14daObjDpBrock_c8BehaviorEv[0],         &_ZN8dActor_c14BeforeBehaviorEv[0],
};
Lay3 data_ov025_02113934 = {
    &_ZN8dActor_c13AfterBehaviorEj[0],
    &_ZN14daObjDpBrock_c6RenderEv[0],
    &_ZN8dActor_c12BeforeRenderEv[0],
    &_ZN8dActor_c11AfterRenderEj[0],
    &_ZN7fBase_c16OnPendingDestroyEv[0],
    &_ZN7fBase_c9Virtual34Ejj[0],
    &_ZN7fBase_c9Virtual38Ejj[0],
    &_ZN7fBase_c13OnHeapCreatedEv[0],
    &_ZN14daObjDpBrock_cD1Ev[0],
    &_ZN14daObjDpBrock_cD0Ev[0],
    &_ZN8dActor_c13OnYoshiTryEatEv[0],
    &_ZN8dActor_c13OnTurnIntoEggER7daPly_c[0],
    &_ZN8dActor_c9Virtual50Ev[0],
    &_ZN8dActor_c15OnGroundPoundedERS_[0],
    &_ZN8dActor_c11OnAttacked1ERS_[0],
    &_ZN8dActor_c11OnAttacked2ERS_[0],
    &_ZN8dActor_c8OnKickedERS_[0],
    &_ZN8dActor_c8OnPushedERS_[0],
    &_ZN8dActor_c24OnHitByCannonBlastedCharERS_[0],
};
