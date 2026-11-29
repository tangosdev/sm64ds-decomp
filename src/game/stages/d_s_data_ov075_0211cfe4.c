#include "types.h"

#pragma define_section sec_data_entry_sprite_gap9 ".data.entry_sprite_gap9"                        \
                                                  ".data.entry_sprite_gap9"                        \
                                                  ".data.entry_sprite_gap9" far_data
#pragma section sec_data_entry_sprite_gap9 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 f000;
    void *f004;
    u32 f008;
    void *f00c;
    u32 f010;
    void *f014;
    u32 f018;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211cfe4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov075_0211cfe8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211c7f8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211ca94[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cc04[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211c934[];

Lay0 data_ov075_0211cfe4 = {
    &data_ov075_0211c7f8[0],
};
Lay1 data_ov075_0211cfe8 = {
    0x00000006, &data_ov075_0211ca94[0], 0x00000006, &data_ov075_0211cc04[0],
    0x00000005, &data_ov075_0211c934[0], 0x00000004,
};

#pragma section sec_data_entry_sprite_gap9 end
