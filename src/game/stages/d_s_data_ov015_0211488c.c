#include "types.h"

#pragma define_section sec_data_gap6 ".data_gap6"                                                  \
                                     ".data_gap6"                                                  \
                                     ".data_gap6" far_data
#pragma section sec_data_gap6 begin

typedef struct {
    u32 w[3];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS16daObjFallBlock_c;

Lay0 _ZTS16daObjFallBlock_c = {{
    0x61643631,
    0x466a624f,
    0x426c6c61,
}};

#pragma section sec_data_gap6 end
