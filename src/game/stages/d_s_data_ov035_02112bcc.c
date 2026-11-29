#include "types.h"

#pragma define_section sec_data_m11Rest ".data.m11Rest"                                            \
                                        ".data.m11Rest"                                            \
                                        ".data.m11Rest" far_data
#pragma section sec_data_m11Rest begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
    void *f018;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov035_02112bdc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTV16daObjCtMecha11_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov035_02112bec;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN16daObjCtMecha11_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c14BeforeBehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN16daObjCtMecha11_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN16daObjCtMecha11_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13AfterBehaviorEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN16daObjCtMecha11_c6RenderEv[];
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

Lay0 data_ov035_02112bdc = {
    &_ZN8dActor_c22BeforeCleanupResourcesEv[0],
    &_ZN8dActor_c21AfterCleanupResourcesEj[0],
    &_ZN16daObjCtMecha11_c8BehaviorEv[0],
    &_ZN8dActor_c14BeforeBehaviorEv[0],
};
Lay1 _ZTV16daObjCtMecha11_c = {
    &_ZN16daObjCtMecha11_c13InitResourcesEv[0],
    &_ZN8dActor_c19BeforeInitResourcesEv[0],
    &_ZN8dActor_c18AfterInitResourcesEj[0],
    &_ZN16daObjCtMecha11_c16CleanupResourcesEv[0],
};
Lay2 data_ov035_02112bec = {
    &_ZN8dActor_c13AfterBehaviorEj[0],   &_ZN16daObjCtMecha11_c6RenderEv[0],
    &_ZN8dActor_c12BeforeRenderEv[0],    &_ZN8dActor_c11AfterRenderEj[0],
    &_ZN7fBase_c16OnPendingDestroyEv[0], &_ZN7fBase_c9Virtual34Ejj[0],
    &_ZN7fBase_c9Virtual38Ejj[0],
};

#pragma section sec_data_m11Rest end
