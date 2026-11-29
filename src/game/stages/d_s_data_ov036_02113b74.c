#include "types.h"

#pragma define_section sec_data_gap7 ".data.gap7"                                                  \
                                     ".data.gap7"                                                  \
                                     ".data.gap7" far_data
#pragma section sec_data_gap7 begin

typedef struct {
    void *f000;
    void *f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV19daObjRc_Kaitendai_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN19daObjRc_Kaitendai_c13InitResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19BeforeInitResourcesEv[];

Lay0 _ZTV19daObjRc_Kaitendai_c = {
    &_ZN19daObjRc_Kaitendai_c13InitResourcesEv[0],
    &_ZN8dActor_c19BeforeInitResourcesEv[0],
};

#pragma section sec_data_gap7 end
