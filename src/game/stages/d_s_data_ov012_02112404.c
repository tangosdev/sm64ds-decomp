#include "types.h"

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov012_02112404;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTV14daObjC0Water_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI14daObjC0Water_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjC0Water_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjC0Water_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];

Lay0 data_ov012_02112404 = {
    &_ZTI14daObjC0Water_c[0],
};
Lay1 _ZTV14daObjC0Water_c = {
    &_ZN14daObjC0Water_c13InitResourcesEv[0],   &_ZN8dActor_c19BeforeInitResourcesEv[0],
    &_ZN8dActor_c18AfterInitResourcesEj[0],     &_ZN14daObjC0Water_c16CleanupResourcesEv[0],
    &_ZN8dActor_c22BeforeCleanupResourcesEv[0],
};
