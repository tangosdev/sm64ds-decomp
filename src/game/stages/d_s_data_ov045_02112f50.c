#include "types.h"

typedef struct {
    void *f000;
    void *f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV19daObjKm2_Ukishima_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN19daObjKm2_Ukishima_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];

Lay0 _ZTV19daObjKm2_Ukishima_c = {
    &_ZN19daObjKm2_Ukishima_c13InitResourcesEv[0],
    &_ZN8dActor_c19BeforeInitResourcesEv[0],
};
