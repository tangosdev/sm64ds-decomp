#include "types.h"

#pragma define_section sec_data_ov060Tail ".data.ov060Tail"                                        \
                                          ".data.ov060Tail"                                        \
                                          ".data.ov060Tail" far_data
#pragma section sec_data_ov060Tail begin

typedef struct {
    u32 w[3];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS9daFRing_c;

Lay0 _ZTS9daFRing_c = {{
    0x46616439,
    0x676e6952,
    0x0000635f,
}};

#pragma section sec_data_ov060Tail end
