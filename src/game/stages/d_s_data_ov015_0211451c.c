#include "types.h"

#pragma define_section sec_data_gap2 ".data_gap2"                                                  \
                                     ".data_gap2"                                                  \
                                     ".data_gap2" far_data
#pragma section sec_data_gap2 begin

typedef struct {
    u32 w[6];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS19daObjBk_Dossunbar_c;

Lay0 _ZTS19daObjBk_Dossunbar_c = {{
    0x61643931,
    0x426a624f,
    0x6f445f6b,
    0x6e757373,
    0x5f726162,
    0x00000063,
}};

#pragma section sec_data_gap2 end
