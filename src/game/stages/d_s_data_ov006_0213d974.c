#include "types.h"

#pragma define_section sec_data_gap59 ".data.gap59"                                                \
                                      ".data.gap59"                                                \
                                      ".data.gap59" far_data
#pragma section sec_data_gap59 begin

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
    u32 f04c;
    u32 f050;
    void *f054;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sPachinkoWaveSlots;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI15dScMgPachinko_c[];

Lay0 sPachinkoWaveSlots = {
    0x01000001, 0x00000000,
    0x01000000, 0x00010000,
    0x00000100, 0x00000100,
    0x00000001, 0x01000001,
    0x01000001, 0x00000001,
    0x01000100, 0x00000100,
    0x00010000, 0x00010001,
    0x01000001, 0x01000001,
    0x00010100, 0x00010001,
    0x01000101, 0x00000100,
    0x00000000, &_ZTI15dScMgPachinko_c[0],
};

#pragma section sec_data_gap59 end
