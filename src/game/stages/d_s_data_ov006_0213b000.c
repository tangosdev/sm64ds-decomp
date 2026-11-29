#include "types.h"

#pragma define_section sec_data_gap46 ".data.gap46"                                                \
                                      ".data.gap46"                                                \
                                      ".data.gap46" far_data
#pragma section sec_data_gap46 begin

typedef struct {
    void *f000;
    void *f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI22dMg3DHeyhoObjAdapter_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi17__class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS22dMg3DHeyhoObjAdapter_c[];

Lay0 _ZTI22dMg3DHeyhoObjAdapter_c = {
    &_ZTVN3abi17__class_type_infoE[0],
    &_ZTS22dMg3DHeyhoObjAdapter_c[0],
};

#pragma section sec_data_gap46 end
