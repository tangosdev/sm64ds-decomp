#include "types.h"

#pragma define_section sec_data_gap1 ".data.gap1"                                                  \
                                     ".data.gap1"                                                  \
                                     ".data.gap1" far_data
#pragma section sec_data_gap1 begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay2;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay3;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay4;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay5;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay6;
typedef struct {
    u32 w[4];
} Lay7;
typedef struct {
    u32 w[4];
} Lay8;
typedef struct {
    u32 w[4];
} Lay9;
typedef struct {
    u32 w[4];
} Lay10;
typedef struct {
    u32 w[4];
} Lay11;
typedef struct {
    u32 w[4];
} Lay12;
typedef struct {
    u32 w[4];
} Lay13;
typedef struct {
    u32 w[4];
} Lay14;
typedef struct {
    u32 w[8];
} Lay15;
typedef struct {
    u32 w[8];
} Lay16;
typedef struct {
    u32 w[8];
} Lay17;
typedef struct {
    u32 w[8];
} Lay18;
typedef struct {
    u32 w[8];
} Lay19;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02133898;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02133890;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_021338a0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_021338d0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_021338c4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov006_021338b8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov006_021338ac;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_ov006_0213391c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 data_ov006_021338ec;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 data_ov006_0213390c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay10 data_ov006_0213392c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay11 data_ov006_0213393c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay12 data_ov006_0213394c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay13 data_ov006_021338dc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay14 data_ov006_021338fc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay15 data_ov006_0213397c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay16 data_ov006_0213399c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay17 data_ov006_0213395c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay18 data_ov006_021339bc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay19 data_ov006_021339dc;

Lay0 data_ov006_02133898 = {{
    0x81f040f8,
    0xffff0118,
}};
Lay1 data_ov006_02133890 = {{
    0x81f040f8,
    0xffff1118,
}};
Lay2 data_ov006_021338a0 = {
    &data_ov006_0213394c,
    &data_ov006_021338dc,
    &data_ov006_0213397c,
};
Lay3 data_ov006_021338d0 = {
    &data_ov006_0213391c,
    &data_ov006_021338fc,
    &data_ov006_021339dc,
};
Lay4 data_ov006_021338c4 = {
    &data_ov006_02133890,
    &data_ov006_02133898,
    &data_ov006_021339bc,
};
Lay5 data_ov006_021338b8 = {
    &data_ov006_021338ec,
    &data_ov006_0213390c,
    &data_ov006_0213399c,
};
Lay6 data_ov006_021338ac = {
    &data_ov006_0213392c,
    &data_ov006_0213393c,
    &data_ov006_0213395c,
};
Lay7 data_ov006_0213391c = {{
    0x81ef40f8,
    0x00001118,
    0x000f80f8,
    0xffff111c,
}};
Lay8 data_ov006_021338ec = {{
    0x81f040f8,
    0x00001118,
    0x001080f8,
    0xffff111c,
}};
Lay9 data_ov006_0213390c = {{
    0x81f040f8,
    0x00000118,
    0x001080f8,
    0xffff011c,
}};
Lay10 data_ov006_0213392c = {{
    0x81f040f8,
    0x00001118,
    0x001080f8,
    0xffff111c,
}};
Lay11 data_ov006_0213393c = {{
    0x81f040f8,
    0x00000118,
    0x001080f8,
    0xffff011c,
}};
Lay12 data_ov006_0213394c = {{
    0x81ee40f8,
    0x00001118,
    0x000e80f8,
    0xffff111c,
}};
Lay13 data_ov006_021338dc = {{
    0x81ee40f8,
    0x00000118,
    0x000e80f8,
    0xffff011c,
}};
Lay14 data_ov006_021338fc = {{
    0x81ef40f8,
    0x00000118,
    0x000f80f8,
    0xffff011c,
}};
Lay15 data_ov006_0213397c = {{
    0x81e800e8,
    0x00000158,
    0x800880e8,
    0x0000015c,
    0x81e84008,
    0x000001d8,
    0x40080008,
    0xffff01dc,
}};
Lay16 data_ov006_0213399c = {{
    0x81e800e8,
    0x00000158,
    0x800880e8,
    0x0000015c,
    0x81e84008,
    0x000001d8,
    0x40080008,
    0xffff01dc,
}};
Lay17 data_ov006_0213395c = {{
    0x81e800e8,
    0x00000158,
    0x800880e8,
    0x0000015c,
    0x81e84008,
    0x000001d8,
    0x40080008,
    0xffff01dc,
}};
Lay18 data_ov006_021339bc = {{
    0x81e800e8,
    0x00000158,
    0x800880e8,
    0x0000015c,
    0x81e84008,
    0x000001d8,
    0x40080008,
    0xffff01dc,
}};
Lay19 data_ov006_021339dc = {{
    0x81e800e8,
    0x00000158,
    0x800880e8,
    0x0000015c,
    0x81e84008,
    0x000001d8,
    0x40080008,
    0xffff01dc,
}};

#pragma section sec_data_gap1 end
