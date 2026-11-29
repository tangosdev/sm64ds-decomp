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
extern Lay0 data_ov015_021144d8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN19daObjBk_Dossunbar_c15ExecuteWaitHomeEv[];

Lay0 data_ov015_021144d8 = {
    &_ZN19daObjBk_Dossunbar_c15ExecuteWaitHomeEv[0],
    0x00000000,
};

#pragma section sec_data_gap2 end
