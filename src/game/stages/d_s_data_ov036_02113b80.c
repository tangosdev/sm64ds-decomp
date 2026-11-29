#include "types.h"

#pragma define_section sec_data_gap7 ".data.gap7"                                                  \
                                     ".data.gap7"                                                  \
                                     ".data.gap7" far_data
#pragma section sec_data_gap7 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov036_02113b80;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN19daObjRc_Kaitendai_c16CleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c22BeforeCleanupResourcesEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c21AfterCleanupResourcesEj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN16daObjKaitendai_c8BehaviorEv[];

Lay0 data_ov036_02113b80 = {
    &_ZN19daObjRc_Kaitendai_c16CleanupResourcesEv[0],
    &_ZN8dActor_c22BeforeCleanupResourcesEv[0],
    &_ZN8dActor_c21AfterCleanupResourcesEj[0],
    &_ZN16daObjKaitendai_c8BehaviorEv[0],
};

#pragma section sec_data_gap7 end
