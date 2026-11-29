#include "types.h"

#pragma define_section sec_data_vt ".data.vt"                                                      \
                                   ".data.vt"                                                      \
                                   ".data.vt" far_data
#pragma section sec_data_vt begin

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
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV11dScMiniGm_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN11dScMiniGm_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN11dScMiniGm_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN11dScMiniGm_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c14BeforeBehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c13AfterBehaviorEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN11dScMiniGm_c6RenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c12BeforeRenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dScene_c11AfterRenderEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN11dScMiniGm_c16OnPendingDestroyEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c9Virtual34Ejj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c9Virtual38Ejj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c13OnHeapCreatedEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN11dScMiniGm_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN11dScMiniGm_cD0Ev[];

Lay0 _ZTV11dScMiniGm_c = {
    &_ZN11dScMiniGm_c13InitResourcesEv[0],
    &_ZN8dScene_c19BeforeInitResourcesEv[0],
    &_ZN8dScene_c18AfterInitResourcesEj[0],
    &_ZN11dScMiniGm_c16CleanupResourcesEv[0],
    &_ZN8dScene_c22BeforeCleanupResourcesEv[0],
    &_ZN8dScene_c21AfterCleanupResourcesEj[0],
    &_ZN11dScMiniGm_c8BehaviorEv[0],
    &_ZN8dScene_c14BeforeBehaviorEv[0],
    &_ZN8dScene_c13AfterBehaviorEj[0],
    &_ZN11dScMiniGm_c6RenderEv[0],
    &_ZN8dScene_c12BeforeRenderEv[0],
    &_ZN8dScene_c11AfterRenderEj[0],
    &_ZN11dScMiniGm_c16OnPendingDestroyEv[0],
    &_ZN7fBase_c9Virtual34Ejj[0],
    &_ZN7fBase_c9Virtual38Ejj[0],
    &_ZN7fBase_c13OnHeapCreatedEv[0],
    &_ZN11dScMiniGm_cD1Ev[0],
    &_ZN11dScMiniGm_cD0Ev[0],
};

#pragma section sec_data_vt end
