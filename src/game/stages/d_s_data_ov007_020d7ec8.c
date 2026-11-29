#include "types.h"

#pragma define_section sec_data_gap1 ".data.gap1"                                                  \
                                     ".data.gap1"                                                  \
                                     ".data.gap1" far_data
#pragma section sec_data_gap1 begin

typedef struct {
    u32 f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    u32 f014;
    u32 f018;
    u32 f01c;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov007_020d7ec8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020e08f0[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020dd6c8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020defdc[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020dbdbc[];

Lay0 data_ov007_020d7ec8 = {
    0x00000000,
    &data_ov007_020e08f0[0],
    &data_ov007_020dd6c8[0],
    &data_ov007_020defdc[0],
    &data_ov007_020dbdbc[0],
    0x00000000,
    0x00000000,
    0x00000000,
};

#pragma section sec_data_gap1 end
