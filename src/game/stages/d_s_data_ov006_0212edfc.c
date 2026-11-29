#include "types.h"

#pragma define_section sec_rodata_gap9b ".rodata.gap9b"                                            \
                                        ".rodata.gap9b"                                            \
                                        ".rodata.gap9b" far_data
#pragma section sec_rodata_gap9b begin

typedef struct {
    u32 w[4];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSmartballCellScores;

Lay0 sSmartballCellScores = {{
    0x000001f4,
    0x000007d0,
    0x00000fa0,
    0x00001f40,
}};

#pragma section sec_rodata_gap9b end
