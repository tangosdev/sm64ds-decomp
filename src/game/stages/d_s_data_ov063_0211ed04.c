#include "types.h"

#pragma define_section sec_data_piano ".data.piano"                                                \
                                      ".data.piano"                                                \
                                      ".data.piano" far_data
#pragma section sec_data_piano begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI9daPiano_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS9daPiano_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];

Lay0 _ZTI9daPiano_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS9daPiano_c[0],
    &_ZTI10dBgActor_c[0],
};

#pragma section sec_data_piano end
