#include "types.h"

#pragma define_section sec_data_coinClps ".data.coinClps"                                          \
                                         ".data.coinClps"                                          \
                                         ".data.coinClps" far_data
#pragma section sec_data_coinClps begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    u32 f020;
    u32 f024;
    u32 f028;
    u32 f02c;
    u32 f030;
    u32 f034;
    void *f038;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov064_0211b834;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gDonketuModelFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gDonketuDeadAnimationFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gDonketuHitAnimationFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gDonketuTurnAnimationFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gDonketuWalkAnimationFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI11daDonketu_c[];

Lay0 data_ov064_0211b834 = {
    &gDonketuModelFile[0],
    &gDonketuDeadAnimationFile[0],
    &gDonketuHitAnimationFile[0],
    &gDonketuTurnAnimationFile[0],
    &gDonketuWalkAnimationFile[0],
    0x0003c000,
    0x00078000,
    0x00001c00,
    0x00000000,
    0x0003c000,
    0x00064000,
    0x0003c000,
    0x000000f7,
    0x00000000,
    &_ZTI11daDonketu_c[0],
};

#pragma section sec_data_coinClps end
