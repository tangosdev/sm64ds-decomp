#include "types.h"

#pragma define_section sec_data_w13b814 ".data.w13b814"                                            \
                                        ".data.w13b814"                                            \
                                        ".data.w13b814" far_data
#pragma section sec_data_w13b814 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI15dScMgCurling2_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS15dScMgCurling2_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI11dScMgBase_c[];

Lay0 _ZTI15dScMgCurling2_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS15dScMgCurling2_c[0],
    &_ZTI11dScMgBase_c[0],
};

#pragma section sec_data_w13b814 end
