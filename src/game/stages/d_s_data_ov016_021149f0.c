#include "types.h"

#pragma define_section sec_data_morayTail ".data.morayTail"                                        \
                                          ".data.morayTail"                                        \
                                          ".data.morayTail" far_data
#pragma section sec_data_morayTail begin

typedef struct {
    u32 w[3];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov016_021149f0;

Lay0 data_ov016_021149f0 = {{
    0x75465f69,
    0x635f656e,
    0x00000000,
}};

#pragma section sec_data_morayTail end
