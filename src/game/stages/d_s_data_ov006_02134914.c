#include "types.h"

#pragma define_section sec_data_gap13 ".data.gap13"                                                \
                                      ".data.gap13"                                                \
                                      ".data.gap13" far_data
#pragma section sec_data_gap13 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    void *f000;
} Lay1;
typedef struct {
    void *f000;
} Lay2;
typedef struct {
    void *f000;
} Lay3;
typedef struct {
    void *f000;
} Lay4;
typedef struct {
    u32 w[8];
} Lay5;
typedef struct {
    u32 w[8];
} Lay6;
typedef struct {
    u32 w[10];
} Lay7;
typedef struct {
    u32 w[14];
} Lay8;
typedef struct {
    u32 w[14];
} Lay9;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213491c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02134918;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02134920;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02134914;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_02134924;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov006_02134928;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov006_02134948;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_ov006_02134968;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 data_ov006_02134990;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 data_ov006_021349c8;

Lay0 data_ov006_0213491c = {
    &data_ov006_02134928,
};
Lay1 data_ov006_02134918 = {
    &data_ov006_02134990,
};
Lay2 data_ov006_02134920 = {
    &data_ov006_02134948,
};
Lay3 data_ov006_02134914 = {
    &data_ov006_02134968,
};
Lay4 data_ov006_02134924 = {
    &data_ov006_021349c8,
};
Lay5 data_ov006_02134928 = {{
    0x41e200f8,
    0x0000c300,
    0x41f100f8,
    0x0000c302,
    0x41fd00f8,
    0x0000c304,
    0x400800f8,
    0xffffc306,
}};
Lay6 data_ov006_02134948 = {{
    0x41e500f8,
    0x0000c300,
    0x41f300f8,
    0x0000c302,
    0x400100f8,
    0x0000c304,
    0x400d00f8,
    0xffffc306,
}};
Lay7 data_ov006_02134968 = {{
    0x41df00f8,
    0x0000c300,
    0x41ef00f8,
    0x0000c302,
    0x41fd00f8,
    0x0000c304,
    0x400700f8,
    0x0000c306,
    0x401400f8,
    0xffffc308,
}};
Lay8 data_ov006_02134990 = {{
    0x41d000f8,
    0x0000c300,
    0x41df00f8,
    0x0000c302,
    0x41eb00f8,
    0x0000c304,
    0x41f600f8,
    0x0000c306,
    0x400400f8,
    0x0000c308,
    0x401200f8,
    0x0000c30a,
    0x402100f8,
    0xffffc30c,
}};
Lay9 data_ov006_021349c8 = {{
    0x41d100f8,
    0x0000c300,
    0x41df00f8,
    0x0000c302,
    0x41ec00f8,
    0x0000c304,
    0x41f900f8,
    0x0000c306,
    0x400700f8,
    0x0000c308,
    0x401500f8,
    0x0000c30a,
    0x402200f8,
    0xffffc30c,
}};

#pragma section sec_data_gap13 end
