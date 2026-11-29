#include "types.h"

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 f000;
    void *f004;
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay2;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov018_021138bc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov018_021138c4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTV14daObjSm_Lift_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov018_021138d8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI14daObjSm_Lift_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjSm_Lift_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjSm_Lift_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjSm_Lift_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c14BeforeBehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13AfterBehaviorEj[];

Lay0 data_ov018_021138bc = {{
    0x01000000,
    0x00000000,
}};
Lay1 data_ov018_021138c4 = {
    0x00000000,
    &_ZTI14daObjSm_Lift_c[0],
};
Lay2 _ZTV14daObjSm_Lift_c = {
    &_ZN14daObjSm_Lift_c13InitResourcesEv[0],
    &_ZN8dActor_c19BeforeInitResourcesEv[0],
    &_ZN8dActor_c18AfterInitResourcesEj[0],
};
Lay3 data_ov018_021138d8 = {
    &_ZN14daObjSm_Lift_c16CleanupResourcesEv[0], &_ZN8dActor_c22BeforeCleanupResourcesEv[0],
    &_ZN8dActor_c21AfterCleanupResourcesEj[0],   &_ZN14daObjSm_Lift_c8BehaviorEv[0],
    &_ZN8dActor_c14BeforeBehaviorEv[0],          &_ZN8dActor_c13AfterBehaviorEj[0],
};
