#include "types.h"

#pragma define_section sec_rodata_gap24 ".rodata.gap24"                                            \
                                        ".rodata.gap24"                                            \
                                        ".rodata.gap24" far_data
#pragma section sec_rodata_gap24 begin

typedef struct {
    u32 f000;
    void *f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    void *f020;
    u32 f024;
    u32 f028;
    u32 f02c;
    u32 f030;
    u32 f034;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov007_020ce8c4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020d7e18[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020d7e20[];

Lay0 data_ov007_020ce8c4 = {
    0x0000ffff, &data_ov007_020d7e18[0], 0x00000001, 0x00000001, 0x00000001, 0x000002bc, 0x02bc02bc,
    0x0000ffff, &data_ov007_020d7e20[0], 0x00000001, 0x00000001, 0x00000001, 0x057802bc, 0x083402bc,
};

#pragma section sec_rodata_gap24 end
