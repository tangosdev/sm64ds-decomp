#include "types.h"

#pragma define_section sec_data_w135120 ".data.w135120"                                            \
                                        ".data.w135120"                                            \
                                        ".data.w135120" far_data
#pragma section sec_data_w135120 begin

typedef struct {
    u32 w[4];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS11daObjPile_c;

Lay0 _ZTS11daObjPile_c = {{
    0x61643131,
    0x506a624f,
    0x5f656c69,
    0x00000063,
}};

#pragma section sec_data_w135120 end
