#include "types.h"

#pragma define_section sec_data_afterDossy ".data.afterDossy"                                      \
                                           ".data.afterDossy"                                      \
                                           ".data.afterDossy" far_data
#pragma section sec_data_afterDossy begin

typedef struct {
    void *f000;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov065_0211cfd0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gCtMechaObj01ModelFile[];

Lay0 data_ov065_0211cfd0 = {
    &gCtMechaObj01ModelFile[0],
};

#pragma section sec_data_afterDossy end
