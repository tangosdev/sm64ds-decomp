#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 w[3];
} Lay1;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay2;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay3;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    void *f020;
} Lay4;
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
    void *f068;
    void *f06c;
    void *f070;
    void *f074;
    void *f078;
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI8daFPkn_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS8daFPkn_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_FIREPAKUN;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 g_profile_PAKUN2;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 g_profile_FIREPAKUN_S;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 _ZTV8daFPkn_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI12dEnemyBase_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z28daFPkn_c_classInit_FIREPAKUNv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z25daFPkn_c_classInit_PAKUN2v[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z30daFPkn_c_classInit_FIREPAKUN_Sv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8daFPkn_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8daFPkn_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8daFPkn_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c14BeforeBehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13AfterBehaviorEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8daFPkn_c6RenderEv[];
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
extern u8 _ZN8daFPkn_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8daFPkn_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8daFPkn_c13OnYoshiTryEatEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8daFPkn_c13OnTurnIntoEggER7daPly_c[];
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
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c15OnHitByMegaCharER7daPly_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19OnHitFromUnderneathERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8daFPkn_c16OnAimedAtWithEggEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c25OnAimedAtWithEggReturnVecEv[];

Lay0 _ZTI8daFPkn_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS8daFPkn_c,
    &_ZTI12dEnemyBase_c[0],
};
Lay1 _ZTS8daFPkn_c = {{
    0x46616438,
    0x5f6e6b50,
    0x00000063,
}};
Lay2 g_profile_FIREPAKUN = {
    &_Z28daFPkn_c_classInit_FIREPAKUNv[0],
    0x006d00fb,
    0x18000002,
    0x00096000,
    0x0012c000,
    0x01000000,
    0x00500000,
};
Lay3 g_profile_PAKUN2 = {
    &_Z25daFPkn_c_classInit_PAKUN2v[0],
    0x006f00fd,
    0x10000006,
    0x00050000,
    0x00050000,
    0x01000000,
    0x00500000,
};
Lay4 g_profile_FIREPAKUN_S = {
    &_Z30daFPkn_c_classInit_FIREPAKUN_Sv[0],
    0x006e00fc,
    0x10000006,
    0x00050000,
    0x00050000,
    0x01000000,
    0x00500000,
    0x00000000,
    &_ZTI8daFPkn_c,
};
Lay5 _ZTV8daFPkn_c = {
    &_ZN8daFPkn_c13InitResourcesEv[0],
    &_ZN8dActor_c19BeforeInitResourcesEv[0],
    &_ZN8dActor_c18AfterInitResourcesEj[0],
    &_ZN8daFPkn_c16CleanupResourcesEv[0],
    &_ZN8dActor_c22BeforeCleanupResourcesEv[0],
    &_ZN8dActor_c21AfterCleanupResourcesEj[0],
    &_ZN8daFPkn_c8BehaviorEv[0],
    &_ZN8dActor_c14BeforeBehaviorEv[0],
    &_ZN8dActor_c13AfterBehaviorEj[0],
    &_ZN8daFPkn_c6RenderEv[0],
    &_ZN8dActor_c12BeforeRenderEv[0],
    &_ZN8dActor_c11AfterRenderEj[0],
    &_ZN7fBase_c16OnPendingDestroyEv[0],
    &_ZN7fBase_c9Virtual34Ejj[0],
    &_ZN7fBase_c9Virtual38Ejj[0],
    &_ZN7fBase_c13OnHeapCreatedEv[0],
    &_ZN8daFPkn_cD1Ev[0],
    &_ZN8daFPkn_cD0Ev[0],
    &_ZN8daFPkn_c13OnYoshiTryEatEv[0],
    &_ZN8daFPkn_c13OnTurnIntoEggER7daPly_c[0],
    &_ZN8dActor_c9Virtual50Ev[0],
    &_ZN8dActor_c15OnGroundPoundedERS_[0],
    &_ZN8dActor_c11OnAttacked1ERS_[0],
    &_ZN8dActor_c11OnAttacked2ERS_[0],
    &_ZN8dActor_c8OnKickedERS_[0],
    &_ZN8dActor_c8OnPushedERS_[0],
    &_ZN8dActor_c24OnHitByCannonBlastedCharERS_[0],
    &_ZN8dActor_c15OnHitByMegaCharER7daPly_c[0],
    &_ZN8dActor_c19OnHitFromUnderneathERS_[0],
    &_ZN8daFPkn_c16OnAimedAtWithEggEv[0],
    &_ZN8dActor_c25OnAimedAtWithEggReturnVecEv[0],
};
