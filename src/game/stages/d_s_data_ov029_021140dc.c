#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV14daObjWc_Mizu_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjWc_Mizu_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14daObjWc_Mizu_c16CleanupResourcesEv[];

Lay0 _ZTV14daObjWc_Mizu_c = {
    &_ZN14daObjWc_Mizu_c13InitResourcesEv[0],
    &_ZN8dActor_c19BeforeInitResourcesEv[0],
    &_ZN8dActor_c18AfterInitResourcesEj[0],
    &_ZN14daObjWc_Mizu_c16CleanupResourcesEv[0],
};
