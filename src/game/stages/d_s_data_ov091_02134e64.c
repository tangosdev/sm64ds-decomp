#include "types.h"

#pragma define_section sec_data_updownTail ".data.updownTail"                                      \
                                           ".data.updownTail"                                      \
                                           ".data.updownTail" far_data
#pragma section sec_data_updownTail begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI13daLinelift2_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS13daLinelift2_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];

Lay0 _ZTI13daLinelift2_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS13daLinelift2_c[0],
    &_ZTI10dBgActor_c[0],
};

#pragma section sec_data_updownTail end
