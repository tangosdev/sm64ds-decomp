#include "types.h"

#pragma define_section sec_data_casketTail ".data.casketTail"                                      \
                                           ".data.casketTail"                                      \
                                           ".data.casketTail" far_data
#pragma section sec_data_casketTail begin

typedef struct {
    u32 f000;
    void *f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov071_02122ef4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI13daObjCasket_c[];

Lay0 data_ov071_02122ef4 = {
    0x00000000,
    &_ZTI13daObjCasket_c[0],
};

#pragma section sec_data_casketTail end
