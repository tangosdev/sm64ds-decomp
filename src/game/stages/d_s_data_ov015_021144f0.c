#include "types.h"

#pragma define_section sec_data_gap2 ".data_gap2"                                                  \
                                     ".data_gap2"                                                  \
                                     ".data_gap2" far_data
#pragma section sec_data_gap2 begin

typedef struct {
    void *f000;
    u32 f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov015_021144f0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN19daObjBk_Dossunbar_c16ExecuteEaseToMidEv[];

Lay0 data_ov015_021144f0 = {
    &_ZN19daObjBk_Dossunbar_c16ExecuteEaseToMidEv[0],
    0x00000000,
};

#pragma section sec_data_gap2 end
