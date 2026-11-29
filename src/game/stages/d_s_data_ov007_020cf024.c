#include "types.h"

#pragma define_section sec_rodata_gap0 ".rodata.gap0"                                              \
                                       ".rodata.gap0"                                              \
                                       ".rodata.gap0" far_data
#pragma section sec_rodata_gap0 begin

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
    u32 f038;
    void *f03c;
    u32 f040;
    u32 f044;
    u32 f048;
    u32 f04c;
    u32 f050;
} Lay0;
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
    u32 f038;
    void *f03c;
    u32 f040;
    u32 f044;
    u32 f048;
    u32 f04c;
    u32 f050;
} Lay1;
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
    u32 f038;
    void *f03c;
    u32 f040;
    u32 f044;
    u32 f048;
    u32 f04c;
    u32 f050;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov007_020cf078;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov007_020cf024;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov007_020cf0cc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020d7e00[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020d7e08[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020d7e10[];

Lay0 data_ov007_020cf078 = {
    0x0000ffff, &data_ov007_020d7e00[0], 0x00000001, 0x00000001, 0x00000001, 0x00000001, 0x00010001,
    0x0000ffff, &data_ov007_020d7e08[0], 0x00010001, 0x00010001, 0x00000001, 0x00020001, 0x00030001,
    0x0000ffff, &data_ov007_020d7e10[0], 0x00010001, 0x00010001, 0x00000001, 0x00040001, 0x00050001,
};
Lay1 data_ov007_020cf024 = {
    0x0000ffff, &data_ov007_020d7e00[0], 0x00000354, 0x00000354, 0x00000001, 0x00000001, 0x00010001,
    0x0000ffff, &data_ov007_020d7e08[0], 0x00000001, 0x00000001, 0x00000001, 0x00020354, 0x03560354,
    0x0000ffff, &data_ov007_020d7e10[0], 0x00000001, 0x00000001, 0x00000001, 0x06aa0354, 0x09fe0354,
};
Lay2 data_ov007_020cf0cc = {
    0x0000ffff, &data_ov007_020d7e00[0], 0x00000029, 0x00000029, 0x00000001, 0x00000001, 0x00010001,
    0x0000ffff, &data_ov007_020d7e08[0], 0x00290001, 0x00290001, 0x00000001, 0x00020029, 0x002b0029,
    0x0000ffff, &data_ov007_020d7e10[0], 0x00290001, 0x00290001, 0x00000001, 0x00540029, 0x007d0029,
};

#pragma section sec_rodata_gap0 end
