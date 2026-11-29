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
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV23dMgTrmpRingObjAdapter_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN23dMgTrmpRingObjAdapter_c5ClearEv[];

Lay0 _ZTV23dMgTrmpRingObjAdapter_c = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, &_ZN23dMgTrmpRingObjAdapter_c5ClearEv[0],
};

#pragma section sec_data_gap50b end
