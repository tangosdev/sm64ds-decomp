#include "types.h"

#pragma define_section sec_data_gap54 ".data.gap54"                                                \
                                      ".data.gap54"                                                \
                                      ".data.gap54" far_data
#pragma section sec_data_gap54 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI12dScMg3DEsp_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS12dScMg3DEsp_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI19dScMgSingle3DBase_c[];

Lay0 _ZTI12dScMg3DEsp_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS12dScMg3DEsp_c[0],
    &_ZTI19dScMgSingle3DBase_c[0],
};

#pragma section sec_data_gap54 end
