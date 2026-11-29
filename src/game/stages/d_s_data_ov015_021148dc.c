#include "types.h"

#pragma define_section sec_data_gap6 ".data_gap6"                                                  \
                                     ".data_gap6"                                                  \
                                     ".data_gap6" far_data
#pragma section sec_data_gap6 begin

typedef struct {
    void *f000;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV20daObjBk_Fall_Block_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN20daObjBk_Fall_Block_c13InitResourcesEv[];

Lay0 _ZTV20daObjBk_Fall_Block_c = {
    &_ZN20daObjBk_Fall_Block_c13InitResourcesEv[0],
};

#pragma section sec_data_gap6 end
