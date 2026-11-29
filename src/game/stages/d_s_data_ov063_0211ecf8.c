#include "types.h"

#pragma define_section sec_data_piano ".data.piano"                                                \
                                      ".data.piano"                                                \
                                      ".data.piano" far_data
#pragma section sec_data_piano begin

typedef struct {
    u32 w[3];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS9daPiano_c;

Lay0 _ZTS9daPiano_c = {{
    0x50616439,
    0x6f6e6169,
    0x0000635f,
}};

#pragma section sec_data_piano end
