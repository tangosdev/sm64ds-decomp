#include "types.h"

#pragma define_section sec_data_gap38 ".data.gap38"                                                \
                                      ".data.gap38"                                                \
                                      ".data.gap38" far_data
#pragma section sec_data_gap38 begin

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
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay4;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay5;
typedef struct {
    u32 w[6];
} Lay6;
typedef struct {
    u32 w[6];
} Lay7;
typedef struct {
    u32 w[8];
} Lay8;
typedef struct {
    u32 w[12];
} Lay9;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213a4a0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0213a4a8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_0213a498;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_0213a490;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 sAmidaPieceSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 sAmidaLaneResultSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov006_0213a4e8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_ov006_0213a4d0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 data_ov006_0213a500;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 data_ov006_0213a520;

Lay0 data_ov006_0213a4a0 = {{
    0x01f800f8,
    0xffff003f,
}};
Lay1 data_ov006_0213a4a8 = {{
    0x01f800f8,
    0xffff001f,
}};
Lay2 data_ov006_0213a498 = {{
    0x01f800f8,
    0xffff005f,
}};
Lay3 data_ov006_0213a490 = {{
    0x01f800f8,
    0xffff007f,
}};
Lay4 sAmidaPieceSprites = {
    &data_ov006_0213a4a8,
    &data_ov006_0213a4a0,
    &data_ov006_0213a498,
    &data_ov006_0213a490,
};
Lay5 sAmidaLaneResultSprites = {
    &data_ov006_0213a500,
    &data_ov006_0213a4e8,
    &data_ov006_0213a520,
    &data_ov006_0213a4d0,
};
Lay6 data_ov006_0213a4e8 = {{
    0x81f0000e,
    0x000020c6,
    0x01f44028,
    0x000040dc,
    0x00040028,
    0xffff40df,
}};
Lay7 data_ov006_0213a4d0 = {{
    0x81e8000e,
    0x000040d2,
    0x8008800e,
    0x000040d6,
    0x41f04028,
    0xffff40dc,
}};
Lay8 data_ov006_0213a500 = {{
    0x81e8000e,
    0x000010c0,
    0x8008800e,
    0x000010c4,
    0x01f44028,
    0x000040dc,
    0x00040028,
    0xffff40df,
}};
Lay9 data_ov006_0213a520 = {{
    0xc1e04006,
    0x000030aa,
    0x41e04026,
    0x0000312a,
    0x40004026,
    0x0000312e,
    0x01e84028,
    0x000040dc,
    0x00084028,
    0x000040de,
    0x01f84028,
    0xffff40dd,
}};

#pragma section sec_data_gap38 end
