#include "types.h"

typedef struct {
    void *f000;
    void *f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV13daObjCloset_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN13daObjCloset_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];

Lay0 _ZTV13daObjCloset_c = {
    &_ZN13daObjCloset_c13InitResourcesEv[0],
    &_ZN8dActor_c19BeforeInitResourcesEv[0],
};
