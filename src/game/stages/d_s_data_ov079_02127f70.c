#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 w[6];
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
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI18daObjBkKillerdai_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS18daObjBkKillerdai_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_BK_KILLER_DAI;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZTV18daObjBkKillerdai_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z28daObjBkKillerdai_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN18daObjBkKillerdai_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN18daObjBkKillerdai_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN18daObjBkKillerdai_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c14BeforeBehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13AfterBehaviorEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN18daObjBkKillerdai_c6RenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c12BeforeRenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c11AfterRenderEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c16OnPendingDestroyEv[];

Lay0 _ZTI18daObjBkKillerdai_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS18daObjBkKillerdai_c,
    &_ZTI10dBgActor_c[0],
};
Lay1 _ZTS18daObjBkKillerdai_c = {{
    0x61643831,
    0x426a624f,
    0x6c694b6b,
    0x6472656c,
    0x635f6961,
    0x00000000,
}};
Lay2 g_profile_BK_KILLER_DAI = {
    &_Z28daObjBkKillerdai_c_classInitv[0],
    0x00c4002b,
    0x00000002,
    0x00000000,
    0x00200000,
    0x01000000,
    0x00000000,
    0x00000000,
    &_ZTI18daObjBkKillerdai_c,
};
Lay3 _ZTV18daObjBkKillerdai_c = {
    &_ZN18daObjBkKillerdai_c13InitResourcesEv[0],
    &_ZN8dActor_c19BeforeInitResourcesEv[0],
    &_ZN8dActor_c18AfterInitResourcesEj[0],
    &_ZN18daObjBkKillerdai_c16CleanupResourcesEv[0],
    &_ZN8dActor_c22BeforeCleanupResourcesEv[0],
    &_ZN8dActor_c21AfterCleanupResourcesEj[0],
    &_ZN18daObjBkKillerdai_c8BehaviorEv[0],
    &_ZN8dActor_c14BeforeBehaviorEv[0],
    &_ZN8dActor_c13AfterBehaviorEj[0],
    &_ZN18daObjBkKillerdai_c6RenderEv[0],
    &_ZN8dActor_c12BeforeRenderEv[0],
    &_ZN8dActor_c11AfterRenderEj[0],
    &_ZN7fBase_c16OnPendingDestroyEv[0],
};
