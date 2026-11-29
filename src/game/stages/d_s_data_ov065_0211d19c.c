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
extern Lay0 data_ov065_0211d19c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov012_021120d8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gCtMechaObj04sModelFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gCtMechaObj04sCollisionFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov010_021121f8[];

Lay0 data_ov065_0211d19c = {
    &data_ov012_021120d8[0],
    &gCtMechaObj04sModelFile[0],
    &gCtMechaObj04sCollisionFile[0],
    &data_ov010_021121f8[0],
};

#pragma section sec_data_afterDossy end
