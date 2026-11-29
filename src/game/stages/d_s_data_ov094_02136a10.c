#include "types.h"

#pragma define_section sec_data_owlGap ".data.owlGap"                                              \
                                       ".data.owlGap"                                              \
                                       ".data.owlGap" far_data
#pragma section sec_data_owlGap begin

typedef struct {
    u32 w[3];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS7daOwl_c;

Lay0 _ZTS7daOwl_c = {{
    0x4f616437,
    0x635f6c77,
    0x00000000,
}};

#pragma section sec_data_owlGap end
