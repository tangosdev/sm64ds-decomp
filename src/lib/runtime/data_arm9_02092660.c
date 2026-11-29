#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[1];
} Lay1;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    void *f014;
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
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_02092660;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 gNextSceneId;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_02092668;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZTV8dScene_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI8dScene_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c14BeforeBehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c13AfterBehaviorEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c6RenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c12BeforeRenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c11AfterRenderEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c16OnPendingDestroyEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c9Virtual34Ejj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c9Virtual38Ejj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c13OnHeapCreatedEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_cD0Ev[];

Lay0 data_02092660 = {{
    0x00000001,
}};
Lay1 gNextSceneId = {{
    0x00000187,
}};
Lay2 data_02092668 = {
    0x00001000, 0x00000000, 0x00000000, 0x00001000, 0x00000000, &_ZTI8dScene_c[0],
};
Lay3 _ZTV8dScene_c = {
    &_ZN7fBase_c13InitResourcesEv[0],
    &_ZN8dScene_c19BeforeInitResourcesEv[0],
    &_ZN8dScene_c18AfterInitResourcesEj[0],
    &_ZN7fBase_c16CleanupResourcesEv[0],
    &_ZN8dScene_c22BeforeCleanupResourcesEv[0],
    &_ZN8dScene_c21AfterCleanupResourcesEj[0],
    &_ZN7fBase_c8BehaviorEv[0],
    &_ZN8dScene_c14BeforeBehaviorEv[0],
    &_ZN8dScene_c13AfterBehaviorEj[0],
    &_ZN7fBase_c6RenderEv[0],
    &_ZN8dScene_c12BeforeRenderEv[0],
    &_ZN8dScene_c11AfterRenderEj[0],
    &_ZN7fBase_c16OnPendingDestroyEv[0],
    &_ZN7fBase_c9Virtual34Ejj[0],
    &_ZN7fBase_c9Virtual38Ejj[0],
    &_ZN7fBase_c13OnHeapCreatedEv[0],
    &_ZN8dScene_cD1Ev[0],
    &_ZN8dScene_cD0Ev[0],
};
