#include "types.h"

#pragma define_section sec_data_blockHead ".data.blockHead"                                        \
                                          ".data.blockHead"                                        \
                                          ".data.blockHead" far_data
#pragma section sec_data_blockHead begin

typedef struct {
    u32 w[5];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS15daObjYajirusi_c;

Lay0 _ZTS15daObjYajirusi_c = {{
    0x61643531,
    0x596a624f,
    0x72696a61,
    0x5f697375,
    0x00000063,
}};

#pragma section sec_data_blockHead end
