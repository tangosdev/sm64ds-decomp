#include "types.h"

#pragma define_section sec_data_coinClps ".data.coinClps"                                          \
                                         ".data.coinClps"                                          \
                                         ".data.coinClps" far_data
#pragma section sec_data_coinClps begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI12daBDonketu_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS12daBDonketu_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov009_021138bc[];

Lay0 _ZTI12daBDonketu_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS12daBDonketu_c[0],
    &data_ov009_021138bc[0],
};

#pragma section sec_data_coinClps end
