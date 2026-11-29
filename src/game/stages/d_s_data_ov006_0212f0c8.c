#include "types.h"

#pragma define_section sec_rodata_after_sound ".rodata.after_sound"                                \
                                              ".rodata.after_sound"                                \
                                              ".rodata.after_sound" far_data
#pragma section sec_rodata_after_sound begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[8];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sTrmpRowScreenY;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sTrmpBrushPltt;

Lay0 sTrmpRowScreenY = {{
    0xffffffd0,
    0x00000078,
}};
Lay1 sTrmpBrushPltt = {{
    0x00000000,
    0x00007fff,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
}};

#pragma section sec_rodata_after_sound end
