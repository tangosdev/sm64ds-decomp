#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay0;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    void *f020;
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
    void *f02c;
    void *f030;
    void *f034;
    void *f038;
    void *f03c;
    void *f040;
    void *f044;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTVN7dScMB_c15graphCallback_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTSN7dScMB_c15graphCallback_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTV7dScMB_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7dScMB_c15graphCallback_c14GraphCallback0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dGraph_c10callback_c14GraphCallback1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7dScMB_c15graphCallback_c14GraphCallback2Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7dScMB_c15graphCallback_c14GraphCallback3Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI7dScMB_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7dScMB_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7dScMB_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7dScMB_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c14BeforeBehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c13AfterBehaviorEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7dScMB_c6RenderEv[];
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
extern u8 _ZN7dScMB_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7dScMB_cD0Ev[];

Lay0 _ZTVN7dScMB_c15graphCallback_cE = {
    &_ZN7dScMB_c15graphCallback_c14GraphCallback0Ev[0],
    &_ZN8dGraph_c10callback_c14GraphCallback1Ev[0],
    &_ZN7dScMB_c15graphCallback_c14GraphCallback2Ev[0],
    &_ZN7dScMB_c15graphCallback_c14GraphCallback3Ev[0],
};
Lay1 _ZTSN7dScMB_c15graphCallback_cE = {
    0x5364374e, 0x5f424d63, 0x67353163, 0x68706172,       0x6c6c6143,
    0x6b636162, 0x0045635f, 0x00000000, &_ZTI7dScMB_c[0],
};
Lay2 _ZTV7dScMB_c = {
    &_ZN7dScMB_c13InitResourcesEv[0],
    &_ZN8dScene_c19BeforeInitResourcesEv[0],
    &_ZN8dScene_c18AfterInitResourcesEj[0],
    &_ZN7dScMB_c16CleanupResourcesEv[0],
    &_ZN8dScene_c22BeforeCleanupResourcesEv[0],
    &_ZN8dScene_c21AfterCleanupResourcesEj[0],
    &_ZN7dScMB_c8BehaviorEv[0],
    &_ZN8dScene_c14BeforeBehaviorEv[0],
    &_ZN8dScene_c13AfterBehaviorEj[0],
    &_ZN7dScMB_c6RenderEv[0],
    &_ZN8dScene_c12BeforeRenderEv[0],
    &_ZN8dScene_c11AfterRenderEj[0],
    &_ZN7fBase_c16OnPendingDestroyEv[0],
    &_ZN7fBase_c9Virtual34Ejj[0],
    &_ZN7fBase_c9Virtual38Ejj[0],
    &_ZN7fBase_c13OnHeapCreatedEv[0],
    &_ZN7dScMB_cD1Ev[0],
    &_ZN7dScMB_cD0Ev[0],
};
