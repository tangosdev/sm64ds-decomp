#include "types.h"

#pragma define_section sec_data_w13b814 ".data.w13b814"                                            \
                                        ".data.w13b814"                                            \
                                        ".data.w13b814" far_data
#pragma section sec_data_w13b814 begin

typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    u32 f020;
    u32 f024;
    u32 f028;
    u32 f02c;
    u32 f030;
    u32 f034;
    u32 f038;
    u32 f03c;
    u32 f040;
    u32 f044;
    u32 f048;
    void *f04c;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sCardFaceSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI11dScMgCard_c[];

Lay0 sCardFaceSprites = {
    0x00000000, 0x00000000, 0x00000000, 0x00020001, 0x00030004,
    0x00010000, 0x00060002, 0x00000005, 0x00020001, 0x00070008,
    0x00010000, 0x000a0002, 0x00000009, 0x00020001, 0x000b000c,
    0x00010000, 0x000e0002, 0x0000000d, 0x00000000, &_ZTI11dScMgCard_c[0],
};

#pragma section sec_data_w13b814 end
