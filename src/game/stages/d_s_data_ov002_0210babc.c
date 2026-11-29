#include "types.h"

#pragma define_section sec_data_w10babc ".data.w10babc"                                            \
                                        ".data.w10babc"                                            \
                                        ".data.w10babc" far_data
#pragma section sec_data_w10babc begin

typedef struct {
    void *f000;
    void *f004;
    u32 f008;
    u32 f00c;
    void *f010;
    u32 f014;
    void *f018;
    u32 f01c;
    u32 f020;
    void *f024;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTIN8daDemo_c10anmModel_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi21__vmi_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTSN8daDemo_c10anmModel_cE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTIN8daDemo_c7param_cE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI14dExtAnmModel_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTIN8daDemo_c13simpleModel_cE[];

Lay0 _ZTIN8daDemo_c10anmModel_cE = {
    &_ZTVN3abi21__vmi_class_type_infoE[0],
    &_ZTSN8daDemo_c10anmModel_cE[0],
    0x00000000,
    0x00000002,
    &_ZTIN8daDemo_c7param_cE[0],
    0x00006402,
    &_ZTI14dExtAnmModel_c[0],
    0x00000002,
    0x00000000,
    &_ZTIN8daDemo_c13simpleModel_cE[0],
};

#pragma section sec_data_w10babc end
