#include "types.h"

#pragma define_section sec_data_w135120 ".data.w135120"                                            \
                                        ".data.w135120"                                            \
                                        ".data.w135120" far_data
#pragma section sec_data_w135120 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI7daDsn_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS7daDsn_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov009_021137f8[];

Lay0 _ZTI7daDsn_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS7daDsn_c[0],
    &data_ov009_021137f8[0],
};

#pragma section sec_data_w135120 end
