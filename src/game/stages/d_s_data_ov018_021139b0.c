#include "types.h"

typedef struct {
    u32 f000;
    u32 f004;
    void *f008;
} Lay0;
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
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov018_021139b0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTV10daPgMthr_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10daPgMthr_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10daPgMthr_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10daPgMthr_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10daPgMthr_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c14BeforeBehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13AfterBehaviorEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10daPgMthr_c6RenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c12BeforeRenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c11AfterRenderEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10daPgMthr_c16OnPendingDestroyEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c9Virtual34Ejj[];

Lay0 data_ov018_021139b0 = {
    0x00af0000,
    0x00000000,
    &_ZTI10daPgMthr_c[0],
};
Lay1 _ZTV10daPgMthr_c = {
    &_ZN10daPgMthr_c13InitResourcesEv[0],
    &_ZN8dActor_c19BeforeInitResourcesEv[0],
    &_ZN8dActor_c18AfterInitResourcesEj[0],
    &_ZN10daPgMthr_c16CleanupResourcesEv[0],
    &_ZN8dActor_c22BeforeCleanupResourcesEv[0],
    &_ZN8dActor_c21AfterCleanupResourcesEj[0],
    &_ZN10daPgMthr_c8BehaviorEv[0],
    &_ZN8dActor_c14BeforeBehaviorEv[0],
    &_ZN8dActor_c13AfterBehaviorEj[0],
    &_ZN10daPgMthr_c6RenderEv[0],
    &_ZN8dActor_c12BeforeRenderEv[0],
    &_ZN8dActor_c11AfterRenderEj[0],
    &_ZN10daPgMthr_c16OnPendingDestroyEv[0],
    &_ZN7fBase_c9Virtual34Ejj[0],
};
