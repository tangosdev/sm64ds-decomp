#include "types.h"

#pragma define_section sec_data_entry_gap2 ".data.entry_gap2"                                      \
                                           ".data.entry_gap2"                                      \
                                           ".data.entry_gap2" far_data
#pragma section sec_data_entry_gap2 begin

typedef struct {
    void *f000;
    u32 f004;
    void *f008;
    u32 f00c;
    void *f010;
    u32 f014;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211ca4c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cd04[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cd2c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211ccdc[];

Lay0 data_ov075_0211ca4c = {
    &data_ov075_0211cd04[0], 0x00000003, &data_ov075_0211cd2c[0], 0x00000003,
    &data_ov075_0211ccdc[0], 0x000000c8,
};

#pragma section sec_data_entry_gap2 end
