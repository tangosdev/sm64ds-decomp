#include "types.h"

#pragma define_section sec_data_entry_sprite_gap9 ".data.entry_sprite_gap9"                        \
                                                  ".data.entry_sprite_gap9"                        \
                                                  ".data.entry_sprite_gap9" far_data
#pragma section sec_data_entry_sprite_gap9 begin

typedef struct {
    void *f000;
    u32 f004;
} Lay0;
typedef struct {
    void *f000;
    u32 f004;
} Lay1;
typedef struct {
    void *f000;
    u32 f004;
} Lay2;
typedef struct {
    void *f000;
    u32 f004;
} Lay3;
typedef struct {
    u32 w[6];
} Lay4;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211cc5c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov075_0211cc54;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov075_0211cc4c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov075_0211cc44;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov075_0211cc64;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cfe4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cfb4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cc24[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211caac[];

Lay0 data_ov075_0211cc5c = {
    &data_ov075_0211cfe4[0],
    0x00000006,
};
Lay1 data_ov075_0211cc54 = {
    &data_ov075_0211cfb4[0],
    0x00000006,
};
Lay2 data_ov075_0211cc4c = {
    &data_ov075_0211cc24[0],
    0x00000004,
};
Lay3 data_ov075_0211cc44 = {
    &data_ov075_0211caac[0],
    0x00000003,
};
Lay4 data_ov075_0211cc64 = {{
    0x81ba00d0,
    0x00000380,
    0x81d600d0,
    0x00000384,
    0x81f200d0,
    0x00000388,
}};

#pragma section sec_data_entry_sprite_gap9 end
