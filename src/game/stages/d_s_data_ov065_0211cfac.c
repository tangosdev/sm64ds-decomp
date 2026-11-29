#include "types.h"

#pragma define_section sec_data_afterDossy ".data.afterDossy"                                      \
                                           ".data.afterDossy"                                      \
                                           ".data.afterDossy" far_data
#pragma section sec_data_afterDossy begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 w[6];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI20daObjCtRotateBlock_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS20daObjCtRotateBlock_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];

Lay0 _ZTI20daObjCtRotateBlock_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS20daObjCtRotateBlock_c,
    &_ZTI10dBgActor_c[0],
};
Lay1 _ZTS20daObjCtRotateBlock_c = {{
    0x61643032,
    0x436a624f,
    0x746f5274,
    0x42657461,
    0x6b636f6c,
    0x0000635f,
}};

#pragma section sec_data_afterDossy end
