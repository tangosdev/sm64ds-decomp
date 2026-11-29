#include "types.h"

#pragma define_section sec_data_gap2 ".data_gap2"                                                  \
                                     ".data_gap2"                                                  \
                                     ".data_gap2" far_data
#pragma section sec_data_gap2 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 w[6];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI18daObjBkBillboard_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS18daObjBkBillboard_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI8dActor_c[];

Lay0 _ZTI18daObjBkBillboard_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS18daObjBkBillboard_c,
    &_ZTI8dActor_c[0],
};
Lay1 _ZTS18daObjBkBillboard_c = {{
    0x61643831,
    0x426a624f,
    0x6c69426b,
    0x616f626c,
    0x635f6472,
    0x00000000,
}};

#pragma section sec_data_gap2 end
