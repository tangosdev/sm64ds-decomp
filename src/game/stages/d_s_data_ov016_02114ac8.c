#include "types.h"

#pragma define_section sec_data_morayTail ".data.morayTail"                                        \
                                          ".data.morayTail"                                        \
                                          ".data.morayTail" far_data
#pragma section sec_data_morayTail begin

typedef struct {
    u32 w[5];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS16daObjKi_Hasira_c;

Lay0 _ZTS16daObjKi_Hasira_c = {{
    0x61643631,
    0x4b6a624f,
    0x61485f69,
    0x61726973,
    0x0000635f,
}};

#pragma section sec_data_morayTail end
