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
extern Lay0 data_ov064_0211b93c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gBossDonketuModelFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gdaBDonketuDonketuDeadAnimationFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gdaBDonketuDonketuHitAnimationFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gdaBDonketuDonketuTurnAnimationFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gdaBDonketuDonketuWalkAnimationFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI12daBDonketu_c[];

Lay0 data_ov064_0211b93c = {
    &gBossDonketuModelFile[0],
    &gdaBDonketuDonketuDeadAnimationFile[0],
    &gdaBDonketuDonketuHitAnimationFile[0],
    &gdaBDonketuDonketuTurnAnimationFile[0],
    &gdaBDonketuDonketuWalkAnimationFile[0],
    0x0006e000,
    0x0008c000,
    0x00002800,
    0x0003c000,
    0x00078000,
    0x000c8000,
    0x0003c000,
    0x00000011,
    0x00000000,
    &_ZTI12daBDonketu_c[0],
};

#pragma section sec_data_coinClps end
