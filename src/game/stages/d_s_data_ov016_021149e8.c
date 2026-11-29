#include "types.h"

#pragma define_section sec_data_morayTail ".data.morayTail"                                        \
                                          ".data.morayTail"                                        \
                                          ".data.morayTail" far_data
#pragma section sec_data_morayTail begin

typedef struct {
    u32 w[2];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS14daObjKi_Fune_c;

Lay0 _ZTS14daObjKi_Fune_c = {{
    0x61643431,
    0x4b6a624f,
}};

#pragma section sec_data_morayTail end
