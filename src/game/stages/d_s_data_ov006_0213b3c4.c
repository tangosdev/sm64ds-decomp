#include "types.h"

#pragma define_section sec_data_gap50b ".data.gap50b"                                              \
                                       ".data.gap50b"                                              \
                                       ".data.gap50b" far_data
#pragma section sec_data_gap50b begin

typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    void *f010;
    u32 f014;
    void *f018;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV19dMgTrmpObjAdapter_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN19dMgTrmpObjAdapter_c5ClearEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI23dMgTrmpRingObjAdapter_c[];

Lay0 _ZTV19dMgTrmpObjAdapter_c = {
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    &_ZN19dMgTrmpObjAdapter_c5ClearEv[0],
    0x00000000,
    &_ZTI23dMgTrmpRingObjAdapter_c[0],
};

#pragma section sec_data_gap50b end
