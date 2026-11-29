#include "types.h"

#pragma define_section sec_data_gap0 ".data.gap0"                                                  \
                                     ".data.gap0"                                                  \
                                     ".data.gap0" far_data
#pragma section sec_data_gap0 begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;
typedef struct {
    u32 w[2];
} Lay2;
typedef struct {
    u32 w[2];
} Lay3;
typedef struct {
    u32 w[2];
} Lay4;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay5;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
} Lay6;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
} Lay7;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov007_020d7e00;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov007_020d7e08;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov007_020d7e20;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov007_020d7e18;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov007_020d7e10;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov007_020d7e28;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov007_020d7e38;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_ov007_020d7e50;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020ea6ec[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020e2204[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020e6478[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020f295c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020d9568[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020d8a8c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020d8cb8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020d8ee4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020d9110[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020d933c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020d9794[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020da744[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020db0ac[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020d9ec0[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020d87b8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov007_020d8914[];

Lay0 data_ov007_020d7e00 = {{
    0x65736f6e,
    0x00000000,
}};
Lay1 data_ov007_020d7e08 = {{
    0x5f657965,
    0x0000004c,
}};
Lay2 data_ov007_020d7e20 = {{
    0x79655f6d,
    0x00725f65,
}};
Lay3 data_ov007_020d7e18 = {{
    0x79655f6d,
    0x006c5f65,
}};
Lay4 data_ov007_020d7e10 = {{
    0x5f657965,
    0x00000052,
}};
Lay5 data_ov007_020d7e28 = {
    &data_ov007_020ea6ec[0],
    &data_ov007_020e2204[0],
    &data_ov007_020e6478[0],
    &data_ov007_020f295c[0],
};
Lay6 data_ov007_020d7e38 = {
    &data_ov007_020d9568[0], &data_ov007_020d8a8c[0], &data_ov007_020d8cb8[0],
    &data_ov007_020d8ee4[0], &data_ov007_020d9110[0], &data_ov007_020d933c[0],
};
Lay7 data_ov007_020d7e50 = {
    &data_ov007_020d9794[0], &data_ov007_020da744[0], &data_ov007_020db0ac[0],
    &data_ov007_020d9ec0[0], &data_ov007_020d87b8[0], &data_ov007_020d8914[0],
};

#pragma section sec_data_gap0 end
