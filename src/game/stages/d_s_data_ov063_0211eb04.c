#include "types.h"

#pragma define_section sec_data_tail ".data.tail"                                                  \
                                     ".data.tail"                                                  \
                                     ".data.tail" far_data
#pragma section sec_data_tail begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI20daObjTh_Fall_Block_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS20daObjTh_Fall_Block_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS20daObjWanwanShutter_c[];

Lay0 _ZTI20daObjTh_Fall_Block_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS20daObjTh_Fall_Block_c[0],
    &_ZTS20daObjWanwanShutter_c[0],
};

#pragma section sec_data_tail end
