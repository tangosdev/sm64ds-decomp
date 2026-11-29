#include "types.h"

#pragma define_section sec_data_gap32 ".data.gap32"                                                \
                                      ".data.gap32"                                                \
                                      ".data.gap32" far_data
#pragma section sec_data_gap32 begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    void *f000;
    void *f004;
} Lay1;
typedef struct {
    void *f000;
    void *f004;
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
} Lay5;
typedef struct {
    u32 w[2];
} Lay6;
typedef struct {
    u32 w[2];
} Lay7;
typedef struct {
    void *f000;
    void *f004;
} Lay8;
typedef struct {
    u32 w[2];
} Lay9;
typedef struct {
    u32 w[8];
} Lay10;
typedef struct {
    u32 w[8];
} Lay11;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_021389f8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sSmartballSideSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sSmartballSpringSpritesAlt;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02138a30;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_02138a28;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 sSmartballSpringSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov006_02138a18;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_ov006_02138a10;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 sSmartballPropellerSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 data_ov006_02138a00;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay10 data_ov006_02138a48;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay11 data_ov006_02138a68;

Lay0 data_ov006_021389f8 = {{
    0xc1e000e0,
    0xffff1110,
}};
Lay1 sSmartballSideSprites = {
    &data_ov006_02138a48,
    &data_ov006_02138a68,
};
Lay2 sSmartballSpringSpritesAlt = {
    &data_ov006_02138a30,
    &data_ov006_02138a28,
};
Lay3 data_ov006_02138a30 = {{
    0xc1f080e0,
    0xffff2018,
}};
Lay4 data_ov006_02138a28 = {{
    0xc1f080e0,
    0xffff101c,
}};
Lay5 sSmartballSpringSprites = {
    &data_ov006_02138a18,
    &data_ov006_02138a10,
};
Lay6 data_ov006_02138a18 = {{
    0xc1f080e0,
    0xffff2018,
}};
Lay7 data_ov006_02138a10 = {{
    0xc1f080e0,
    0xffff101c,
}};
Lay8 sSmartballPropellerSprites = {
    &data_ov006_02138a00,
    &data_ov006_021389f8,
};
Lay9 data_ov006_02138a00 = {{
    0xc1e000e0,
    0xffff2108,
}};
Lay10 data_ov006_02138a48 = {{
    0x81e800e8,
    0x0000300c,
    0x800880e8,
    0x00003010,
    0x81e84008,
    0x0000308c,
    0x40080008,
    0xffff3090,
}};
Lay11 data_ov006_02138a68 = {{
    0x81e800e8,
    0x00003012,
    0x800880e8,
    0x00003016,
    0x81e84008,
    0x00003092,
    0x40080008,
    0xffff3096,
}};

#pragma section sec_data_gap32 end
