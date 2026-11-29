#include "types.h"

#pragma define_section sec_data_gap3 ".data.gap3"                                                  \
                                     ".data.gap3"                                                  \
                                     ".data.gap3" far_data
#pragma section sec_data_gap3 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    void *f000;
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
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov014_021148b4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTV20daObjWanwanShutter_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov014_021148b8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN20daObjWanwanShutter_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN20daObjWanwanShutter_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN20daObjWanwanShutter_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c14BeforeBehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13AfterBehaviorEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN20daObjWanwanShutter_c6RenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c12BeforeRenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c11AfterRenderEj[];

Lay0 data_ov014_021148b4 = {
    &_ZN8dActor_c19BeforeInitResourcesEv[0],
};
Lay1 _ZTV20daObjWanwanShutter_c = {
    &_ZN20daObjWanwanShutter_c13InitResourcesEv[0],
};
Lay2 data_ov014_021148b8 = {
    &_ZN8dActor_c18AfterInitResourcesEj[0],     &_ZN20daObjWanwanShutter_c16CleanupResourcesEv[0],
    &_ZN8dActor_c22BeforeCleanupResourcesEv[0], &_ZN8dActor_c21AfterCleanupResourcesEj[0],
    &_ZN20daObjWanwanShutter_c8BehaviorEv[0],   &_ZN8dActor_c14BeforeBehaviorEv[0],
    &_ZN8dActor_c13AfterBehaviorEj[0],          &_ZN20daObjWanwanShutter_c6RenderEv[0],
    &_ZN8dActor_c12BeforeRenderEv[0],           &_ZN8dActor_c11AfterRenderEj[0],
};

#pragma section sec_data_gap3 end
