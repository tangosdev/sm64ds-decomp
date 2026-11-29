#include "types.h"

typedef struct {
    void *f000;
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
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov024_021138c4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTV16daObjDlPyramid_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov024_021138d8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI16daObjDlPyramid_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN16daObjDlPyramid_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN16daObjDlPyramid_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN16daObjDlPyramid_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c14BeforeBehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13AfterBehaviorEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN16daObjDlPyramid_c6RenderEv[];

Lay0 data_ov024_021138c4 = {
    &_ZTI16daObjDlPyramid_c[0],
};
Lay1 _ZTV16daObjDlPyramid_c = {
    &_ZN16daObjDlPyramid_c13InitResourcesEv[0],
    &_ZN8dActor_c19BeforeInitResourcesEv[0],
    &_ZN8dActor_c18AfterInitResourcesEj[0],
    &_ZN16daObjDlPyramid_c16CleanupResourcesEv[0],
};
Lay2 data_ov024_021138d8 = {
    &_ZN8dActor_c22BeforeCleanupResourcesEv[0], &_ZN8dActor_c21AfterCleanupResourcesEj[0],
    &_ZN16daObjDlPyramid_c8BehaviorEv[0],       &_ZN8dActor_c14BeforeBehaviorEv[0],
    &_ZN8dActor_c13AfterBehaviorEj[0],          &_ZN16daObjDlPyramid_c6RenderEv[0],
};
