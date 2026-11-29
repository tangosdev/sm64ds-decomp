#include "types.h"

#pragma define_section sec_data_tail ".data.tail"                                                  \
                                     ".data.tail"                                                  \
                                     ".data.tail" far_data
#pragma section sec_data_tail begin

typedef struct {
    u32 w[6];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS20daObjTh_Fall_Block_c;

Lay0 _ZTS20daObjTh_Fall_Block_c = {{
    0x61643032,
    0x546a624f,
    0x61465f68,
    0x425f6c6c,
    0x6b636f6c,
    0x0000635f,
}};

#pragma section sec_data_tail end
