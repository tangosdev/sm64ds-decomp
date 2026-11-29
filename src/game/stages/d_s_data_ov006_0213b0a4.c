#include "types.h"

#pragma define_section sec_data_gap48 ".data.gap48"                                                \
                                      ".data.gap48"                                                \
                                      ".data.gap48" far_data
#pragma section sec_data_gap48 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    void *f018;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI16dMgJump3DMario_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS16dMgJump3DMario_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI22dMg3DHeyhoObjAdapter_c[];

Lay0 _ZTI16dMgJump3DMario_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS16dMgJump3DMario_c,
    &_ZTI22dMg3DHeyhoObjAdapter_c[0],
};
Lay1 _ZTS16dMgJump3DMario_c = {
    0x4d643631, 0x6d754a67, 0x4d443370, 0x6f697261, 0x0000635f, 0x00000000, &_ZTI16dMgJump3DMario_c,
};

#pragma section sec_data_gap48 end
