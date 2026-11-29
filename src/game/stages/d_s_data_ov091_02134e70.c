#include "types.h"

#pragma define_section sec_data_updownTail ".data.updownTail"                                      \
                                           ".data.updownTail"                                      \
                                           ".data.updownTail" far_data
#pragma section sec_data_updownTail begin

typedef struct {
    u32 w[4];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS13daLinelift2_c;

Lay0 _ZTS13daLinelift2_c = {{
    0x61643331,
    0x656e694c,
    0x7466696c,
    0x00635f32,
}};

#pragma section sec_data_updownTail end
