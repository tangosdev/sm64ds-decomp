#include "types.h"

#pragma define_section sec_data_gap2 ".data_gap2"                                                  \
                                     ".data_gap2"                                                  \
                                     ".data_gap2" far_data
#pragma section sec_data_gap2 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 w[5];
} Lay1;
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
} Lay4;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI17daObjBk_Botaosi_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS17daObjBk_Botaosi_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_BK_BOTAOSI;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZTV17daObjBk_Botaosi_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov015_02114458;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z27daObjBk_Botaosi_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17daObjBk_Botaosi_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17daObjBk_Botaosi_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17daObjBk_Botaosi_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c14BeforeBehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13AfterBehaviorEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17daObjBk_Botaosi_c6RenderEv[];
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
extern u8 _ZN17daObjBk_Botaosi_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17daObjBk_Botaosi_cD0Ev[];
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
extern u8 _ZN17daObjBk_Botaosi_c11OnAttacked2ER8dActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17daObjBk_Botaosi_c8OnKickedER8dActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c8OnPushedERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c24OnHitByCannonBlastedCharERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17daObjBk_Botaosi_c15OnHitByMegaCharER7daPly_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19OnHitFromUnderneathERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c16OnAimedAtWithEggEv[];

Lay0 _ZTI17daObjBk_Botaosi_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS17daObjBk_Botaosi_c,
    &_ZTI10dBgActor_c[0],
};
Lay1 _ZTS17daObjBk_Botaosi_c = {{
    0x61643731,
    0x426a624f,
    0x6f425f6b,
    0x736f6174,
    0x00635f69,
}};
Lay2 g_profile_BK_BOTAOSI = {
    &_Z27daObjBk_Botaosi_c_classInitv[0],
    0x00c5002c,
    0x00000002,
    0x00000000,
    0x01000000,
    0x01000000,
    0x01000000,
    0x00000000,
    &_ZTI17daObjBk_Botaosi_c,
};
Lay3 _ZTV17daObjBk_Botaosi_c = {
    &_ZN17daObjBk_Botaosi_c13InitResourcesEv[0],
    &_ZN8dActor_c19BeforeInitResourcesEv[0],
    &_ZN8dActor_c18AfterInitResourcesEj[0],
    &_ZN17daObjBk_Botaosi_c16CleanupResourcesEv[0],
    &_ZN8dActor_c22BeforeCleanupResourcesEv[0],
    &_ZN8dActor_c21AfterCleanupResourcesEj[0],
    &_ZN17daObjBk_Botaosi_c8BehaviorEv[0],
    &_ZN8dActor_c14BeforeBehaviorEv[0],
    &_ZN8dActor_c13AfterBehaviorEj[0],
    &_ZN17daObjBk_Botaosi_c6RenderEv[0],
    &_ZN8dActor_c12BeforeRenderEv[0],
    &_ZN8dActor_c11AfterRenderEj[0],
    &_ZN7fBase_c16OnPendingDestroyEv[0],
    &_ZN7fBase_c9Virtual34Ejj[0],
};
Lay4 data_ov015_02114458 = {
    &_ZN7fBase_c9Virtual38Ejj[0],
    &_ZN7fBase_c13OnHeapCreatedEv[0],
    &_ZN17daObjBk_Botaosi_cD1Ev[0],
    &_ZN17daObjBk_Botaosi_cD0Ev[0],
    &_ZN8dActor_c13OnYoshiTryEatEv[0],
    &_ZN8dActor_c13OnTurnIntoEggER7daPly_c[0],
    &_ZN8dActor_c9Virtual50Ev[0],
    &_ZN8dActor_c15OnGroundPoundedERS_[0],
    &_ZN8dActor_c11OnAttacked1ERS_[0],
    &_ZN17daObjBk_Botaosi_c11OnAttacked2ER8dActor_c[0],
    &_ZN17daObjBk_Botaosi_c8OnKickedER8dActor_c[0],
    &_ZN8dActor_c8OnPushedERS_[0],
    &_ZN8dActor_c24OnHitByCannonBlastedCharERS_[0],
    &_ZN17daObjBk_Botaosi_c15OnHitByMegaCharER7daPly_c[0],
    &_ZN8dActor_c19OnHitFromUnderneathERS_[0],
    &_ZN8dActor_c16OnAimedAtWithEggEv[0],
};

#pragma section sec_data_gap2 end
