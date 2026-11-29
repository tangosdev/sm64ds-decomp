#include "types.h"

#pragma define_section sec_data_afterDossy ".data.afterDossy"                                      \
                                           ".data.afterDossy"                                      \
                                           ".data.afterDossy" far_data
#pragma section sec_data_afterDossy begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov065_0211d364;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov012_021120f8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gCtMechaObj07ModelFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gCtMechaObj07CollisionFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov012_02112158[];

Lay0 data_ov065_0211d364 = {
    &data_ov012_021120f8[0],
    &gCtMechaObj07ModelFile[0],
    &gCtMechaObj07CollisionFile[0],
    &data_ov012_02112158[0],
};

#pragma section sec_data_afterDossy end
