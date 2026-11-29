#include "types.h"

#pragma define_section sec_data_afterDoorPmf ".data.afterDoorPmf"                                  \
                                             ".data.afterDoorPmf"                                  \
                                             ".data.afterDoorPmf" far_data
#pragma section sec_data_afterDoorPmf begin

typedef struct {
    u32 w[5];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS15daObjPathLift_c;

Lay0 _ZTS15daObjPathLift_c = {{
    0x61643531,
    0x506a624f,
    0x4c687461,
    0x5f746669,
    0x00000063,
}};

#pragma section sec_data_afterDoorPmf end
