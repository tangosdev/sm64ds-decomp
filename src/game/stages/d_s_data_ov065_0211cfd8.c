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
extern Lay0 data_ov065_0211cfd8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov012_02112138[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gCtMechaObj02ModelFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gCtMechaObj02CollisionFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov012_02112178[];

Lay0 data_ov065_0211cfd8 = {
    &data_ov012_02112138[0],
    &gCtMechaObj02ModelFile[0],
    &gCtMechaObj02CollisionFile[0],
    &data_ov012_02112178[0],
};

#pragma section sec_data_afterDossy end
