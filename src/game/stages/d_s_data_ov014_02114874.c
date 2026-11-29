#include "types.h"

#pragma define_section sec_data_gap3 ".data.gap3"                                                  \
                                     ".data.gap3"                                                  \
                                     ".data.gap3" far_data
#pragma section sec_data_gap3 begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[4];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS20daObjWanwanShutter_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov014_0211487c;

Lay0 _ZTS20daObjWanwanShutter_c = {{
    0x61643032,
    0x576a624f,
}};
Lay1 data_ov014_0211487c = {{
    0x61776e61,
    0x7568536e,
    0x72657474,
    0x0000635f,
}};

#pragma section sec_data_gap3 end
