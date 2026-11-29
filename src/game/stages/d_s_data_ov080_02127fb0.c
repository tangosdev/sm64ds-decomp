#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay1;
typedef struct {
    u32 w[4];
} Lay2;
typedef struct {
    u32 w[5];
} Lay3;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay4;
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
} Lay5;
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
} Lay6;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI14daChoro_Rock_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTI11daChoropu_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTS11daChoropu_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZTS14daChoro_Rock_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 g_profile_CHOROPU;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 g_profile_CHORO_ROCK;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 _ZTV14daChoro_Rock_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI12dEnemyBase_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI8dActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z21daChoropu_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z24daChoro_Rock_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daChoro_Rock_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daChoro_Rock_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daChoro_Rock_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c14BeforeBehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13AfterBehaviorEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daChoro_Rock_c6RenderEv[];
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
extern u8 _ZN14daChoro_Rock_cD1Ev[];

Lay0 _ZTI14daChoro_Rock_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS14daChoro_Rock_c,
    &_ZTI12dEnemyBase_c[0],
};
Lay1 _ZTI11daChoropu_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS11daChoropu_c,
    &_ZTI8dActor_c[0],
};
Lay2 _ZTS11daChoropu_c = {{
    0x61643131,
    0x726f6843,
    0x5f75706f,
    0x00000063,
}};
Lay3 _ZTS14daChoro_Rock_c = {{
    0x61643431,
    0x726f6843,
    0x6f525f6f,
    0x635f6b63,
    0x00000000,
}};
Lay4 g_profile_CHOROPU = {
    &_Z21daChoropu_c_classInitv[0],
    0x01330136,
    0x00000002,
    0x00050000,
    0x00050000,
    0x01000000,
    0x00000000,
};
Lay5 g_profile_CHORO_ROCK = {
    &_Z24daChoro_Rock_c_classInitv[0],
    0x01340137,
    0x00000002,
    0x0001e000,
    0x0001e000,
    0x01000000,
    0x00000000,
    0x00000000,
    &_ZTI14daChoro_Rock_c,
};
Lay6 _ZTV14daChoro_Rock_c = {
    &_ZN14daChoro_Rock_c13InitResourcesEv[0],
    &_ZN8dActor_c19BeforeInitResourcesEv[0],
    &_ZN8dActor_c18AfterInitResourcesEj[0],
    &_ZN14daChoro_Rock_c16CleanupResourcesEv[0],
    &_ZN8dActor_c22BeforeCleanupResourcesEv[0],
    &_ZN8dActor_c21AfterCleanupResourcesEj[0],
    &_ZN14daChoro_Rock_c8BehaviorEv[0],
    &_ZN8dActor_c14BeforeBehaviorEv[0],
    &_ZN8dActor_c13AfterBehaviorEj[0],
    &_ZN14daChoro_Rock_c6RenderEv[0],
    &_ZN8dActor_c12BeforeRenderEv[0],
    &_ZN8dActor_c11AfterRenderEj[0],
    &_ZN7fBase_c16OnPendingDestroyEv[0],
    &_ZN7fBase_c9Virtual34Ejj[0],
    &_ZN7fBase_c9Virtual38Ejj[0],
    &_ZN7fBase_c13OnHeapCreatedEv[0],
    &_ZN14daChoro_Rock_cD1Ev[0],
};
