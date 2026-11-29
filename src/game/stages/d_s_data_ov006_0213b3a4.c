#include "types.h"

#pragma define_section sec_data_gap50b ".data.gap50b"                                              \
                                       ".data.gap50b"                                              \
                                       ".data.gap50b" far_data
#pragma section sec_data_gap50b begin

typedef struct {
    u32 f000;
    void *f004;
    void *f008;
    void *f00c;
    u32 f010;
    void *f014;
    u32 f018;
    void *f01c;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sTrmpItemTextureAnim;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0212e05c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0212e054[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0212e130[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0212e094[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI19dMgTrmpObjAdapter_c[];

Lay0 sTrmpItemTextureAnim = {
    0x0000001e,
    &data_ov006_0212e05c[0],
    &data_ov006_0212e054[0],
    &data_ov006_0212e130[0],
    0x00000001,
    &data_ov006_0212e094[0],
    0x00000000,
    &_ZTI19dMgTrmpObjAdapter_c[0],
};

#pragma section sec_data_gap50b end
