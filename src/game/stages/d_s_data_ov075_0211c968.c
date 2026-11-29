#include "types.h"

#pragma define_section sec_data_entry_sprite_gap8 ".data.entry_sprite_gap8"                        \
                                                  ".data.entry_sprite_gap8"                        \
                                                  ".data.entry_sprite_gap8" far_data
#pragma section sec_data_entry_sprite_gap8 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay2;
typedef struct {
    u32 w[5];
} Lay3;
typedef struct {
    u32 w[5];
} Lay4;
typedef struct {
    u32 w[5];
} Lay5;
typedef struct {
    u32 w[5];
} Lay6;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay7;
typedef struct {
    u32 w[5];
} Lay8;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211c9f4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov075_0211c9e0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov075_0211c9cc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov075_0211c9b8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov075_0211c9a4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov075_0211c990;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov075_0211c97c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_ov075_0211c968;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 data_ov075_0211ca08;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cc64[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211d014[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211d0c4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cda4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211d2ac[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cc8c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211d04c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211d104[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211ccb4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211d264[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN3OAM21CONTROLLER_MODE_TEXTSE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov001_020acb68[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov001_020ac64c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov001_020ac218[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov001_020abd98[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_02098be8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_02098c98[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_02098dd8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_02098ef8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_020990f8[];

Lay0 data_ov075_0211c9f4 = {
    &data_ov075_0211cc64[0], &data_ov075_0211d014[0], &data_ov075_0211d0c4[0],
    &data_ov075_0211cda4[0], &data_ov075_0211d2ac[0],
};
Lay1 data_ov075_0211c9e0 = {
    &data_ov075_0211cc8c[0], &data_ov075_0211d04c[0], &data_ov075_0211d104[0],
    &data_ov075_0211ccb4[0], &data_ov075_0211d264[0],
};
Lay2 data_ov075_0211c9cc = {
    &_ZN3OAM21CONTROLLER_MODE_TEXTSE[0],
    &data_ov001_020acb68[0],
    &data_ov001_020ac64c[0],
    &data_ov001_020ac218[0],
    &data_ov001_020abd98[0],
};
Lay3 data_ov075_0211c9b8 = {{
    0x0000a001,
    0x0000a401,
    0x0000a801,
    0x0000ac01,
    0x0000b001,
}};
Lay4 data_ov075_0211c9a4 = {{
    0x0000a006,
    0x0000a406,
    0x0000a806,
    0x0000ac06,
    0x0000b006,
}};
Lay5 data_ov075_0211c990 = {{
    0x0000a008,
    0x0000a408,
    0x0000a808,
    0x0000ac08,
    0x0000b008,
}};
Lay6 data_ov075_0211c97c = {{
    0x0000a002,
    0x0000a402,
    0x0000a802,
    0x0000ac02,
    0x0000b002,
}};
Lay7 data_ov075_0211c968 = {
    &data_02098be8[0], &data_02098c98[0], &data_02098dd8[0], &data_02098ef8[0], &data_020990f8[0],
};
Lay8 data_ov075_0211ca08 = {{
    0x0000a005,
    0x0000a405,
    0x0000a805,
    0x0000ac05,
    0x0000b005,
}};

#pragma section sec_data_entry_sprite_gap8 end
