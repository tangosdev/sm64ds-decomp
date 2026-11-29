#include "types.h"

#pragma define_section sec_data_w135120 ".data.w135120"                                            \
                                        ".data.w135120"                                            \
                                        ".data.w135120" far_data
#pragma section sec_data_w135120 begin

typedef struct {
    u32 w[3];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS7daDsn_c;

Lay0 _ZTS7daDsn_c = {{
    0x44616437,
    0x635f6e73,
    0x00000000,
}};

#pragma section sec_data_w135120 end
