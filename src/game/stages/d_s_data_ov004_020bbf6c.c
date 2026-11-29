#include "types.h"

#pragma define_section sec_data_gap23 ".data.gap23"                                                \
                                      ".data.gap23"                                                \
                                      ".data.gap23" far_data
#pragma section sec_data_gap23 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay1;
typedef struct {
    u32 w[4];
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTIN11dScMgBase_c15graphCallback_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTI11dScMgBase_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTS11dScMgBase_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTSN11dScMgBase_c15graphCallback_cE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTIN8dGraph_c10callback_cE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI8dScene_c[];

Lay0 _ZTIN11dScMgBase_c15graphCallback_cE = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTSN11dScMgBase_c15graphCallback_cE[0],
    &_ZTIN8dGraph_c10callback_cE[0],
};
Lay1 _ZTI11dScMgBase_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS11dScMgBase_c,
    &_ZTI8dScene_c[0],
};
Lay2 _ZTS11dScMgBase_c = {{
    0x53643131,
    0x42674d63,
    0x5f657361,
    0x00000063,
}};

#pragma section sec_data_gap23 end
