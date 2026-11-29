#include "types.h"

#pragma define_section sec_data_gap4b ".data_gap4b"                                                \
                                      ".data_gap4b"                                                \
                                      ".data_gap4b" far_data
#pragma section sec_data_gap4b begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI17daObjBk_Ukisima_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS17daObjBk_Ukisima_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI16daObjKaitendai_c[];

Lay0 _ZTI17daObjBk_Ukisima_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS17daObjBk_Ukisima_c[0],
    &_ZTI16daObjKaitendai_c[0],
};

#pragma section sec_data_gap4b end
