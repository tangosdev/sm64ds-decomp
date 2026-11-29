#include "types.h"

#pragma define_section sec_data_morayTail ".data.morayTail"                                        \
                                          ".data.morayTail"                                        \
                                          ".data.morayTail" far_data
#pragma section sec_data_morayTail begin

typedef struct {
    u32 w[4];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS13daObjKi_Ita_c;

Lay0 _ZTS13daObjKi_Ita_c = {{
    0x61643331,
    0x4b6a624f,
    0x74495f69,
    0x00635f61,
}};

#pragma section sec_data_morayTail end
