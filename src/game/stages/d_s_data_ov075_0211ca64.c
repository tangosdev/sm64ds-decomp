#include "types.h"

#pragma define_section sec_data_entry_gap2 ".data.entry_gap2"                                      \
                                           ".data.entry_gap2"                                      \
                                           ".data.entry_gap2" far_data
#pragma section sec_data_entry_gap2 begin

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
    u32 w[6];
} Lay3;
typedef struct {
    u32 w[6];
} Lay4;
typedef struct {
    void *f000;
    u32 f004;
    void *f008;
    u32 f00c;
    void *f010;
    u32 f014;
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211ca64;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov075_0211ca6c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov075_0211ca74;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov075_0211ca7c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov075_0211ca94;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov075_0211caac;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cd54[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211ca4c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cd7c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cbc4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211ce94[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cec4[];

Lay0 data_ov075_0211ca64 = {
    &data_ov075_0211cd54[0],
    0x00000005,
};
Lay1 data_ov075_0211ca6c = {
    &data_ov075_0211ca4c[0],
    0x00000003,
};
Lay2 data_ov075_0211ca74 = {
    &data_ov075_0211cd7c[0],
    0x00000005,
};
Lay3 data_ov075_0211ca7c = {{
    0x01f800f8,
    0x0000e119,
    0x000b00ef,
    0x0000e11a,
    0x000400fa,
    0xffffe118,
}};
Lay4 data_ov075_0211ca94 = {{
    0x11f000f8,
    0x0000e119,
    0x11dd00ef,
    0x0000e11a,
    0x11e400fa,
    0xffffe118,
}};
Lay5 data_ov075_0211caac = {
    &data_ov075_0211cbc4[0], 0x00000004, &data_ov075_0211ce94[0], 0x00000004,
    &data_ov075_0211cec4[0], 0x00000004,
};

#pragma section sec_data_entry_gap2 end
