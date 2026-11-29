#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    u32 w[9];
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
    void *f018;
    void *f01c;
    void *f020;
    void *f024;
} Lay1;
typedef struct {
    u32 w[12];
} Lay2;
typedef struct {
    u32 w[12];
} Lay3;
typedef struct {
    u32 w[12];
} Lay4;
typedef struct {
    u32 w[12];
} Lay5;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    u32 f020;
    u32 f024;
    u32 f028;
    u32 f02c;
    u32 f030;
    u32 f034;
    void *f038;
} Lay6;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov002_0210bb7c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov002_0210bba0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov002_0210bbf8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov002_0210bc28;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov002_0210bbc8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov002_0210bc58;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov002_0210bc88;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov002_0210bb1c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov002_0210bb3c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov002_0210b9a8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov002_0210b9fc[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov002_0210ba14[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov002_0210ba2c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTIN8daDemo_c10anmModel_cE[];

Lay0 data_ov002_0210bb7c = {{
    0xffdf0000,
    0x00640000,
    0xffe10000,
    0xffed0000,
    0x006a0000,
    0x00000000,
    0x00030000,
    0x00800000,
    0xffd70000,
}};
Lay1 data_ov002_0210bba0 = {
    &data_ov002_0210bbc8,    &data_ov002_0210bbf8,    &data_ov002_0210bb1c[0],
    &data_ov002_0210bb3c[0], &data_ov002_0210b9a8[0], &data_ov002_0210b9fc[0],
    &data_ov002_0210ba14[0], &data_ov002_0210ba2c[0], &data_ov002_0210bc28,
    &data_ov002_0210bc58,
};
Lay2 data_ov002_0210bbf8 = {{
    0x81f480e8,
    0x0000100f,
    0x400480e8,
    0x00001011,
    0x01f44008,
    0x0000108f,
    0x00040008,
    0x00001091,
    0x41f40008,
    0x000070af,
    0x00048008,
    0xffff70b1,
}};
Lay3 data_ov002_0210bc28 = {{
    0x81f480e8,
    0x0000000c,
    0x400480e8,
    0x0000000e,
    0x01f44008,
    0x0000008c,
    0x00040008,
    0x0000008e,
    0x41f40008,
    0x000070ac,
    0x00048008,
    0xffff70ae,
}};
Lay4 data_ov002_0210bbc8 = {{
    0x81f480e8,
    0x00000000,
    0x400480e8,
    0x00000002,
    0x01f44008,
    0x00000080,
    0x00040008,
    0x00000082,
    0x41f40008,
    0x000070a0,
    0x00048008,
    0xffff70a2,
}};
Lay5 data_ov002_0210bc58 = {{
    0x81f480e8,
    0x0000601b,
    0x400480e8,
    0x0000601d,
    0x01f44008,
    0x0000609b,
    0x00040008,
    0x0000609d,
    0x41f40008,
    0x000070bb,
    0x00048008,
    0xffff70bd,
}};
Lay6 data_ov002_0210bc88 = {
    0xff010000, 0x02000101, 0xff010202, 0xff000303, 0xff000404,
    0xff000505, 0xff000606, 0xff000707, 0xff000808, 0xff000909,
    0xff000a0a, 0xff010b0b, 0xff010c0c, 0x00000000, &_ZTIN8daDemo_c10anmModel_cE[0],
};

#pragma section sec_data_w10bb7c end
