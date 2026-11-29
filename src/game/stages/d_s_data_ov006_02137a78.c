#include "types.h"

#pragma define_section sec_data_gap31 ".data.gap31"                                                \
                                      ".data.gap31"                                                \
                                      ".data.gap31" far_data
#pragma section sec_data_gap31 begin

typedef struct {
    void *f000;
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
} Lay5;
typedef struct {
    u32 w[4];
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
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay10;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02137a78;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02137a8c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02137a94;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02137a84;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_02137a7c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 sSmartballPushSwitchSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov006_02137ab8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_ov006_02137ac8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 data_ov006_02137aa8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 data_ov006_02137ad8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay10 sSoundWinSpriteBSprites;

Lay0 data_ov006_02137a78 = {
    &data_ov006_02137a7c,
};
Lay1 data_ov006_02137a8c = {{
    0x81f040f8,
    0xffff0104,
}};
Lay2 data_ov006_02137a94 = {{
    0x81f000ee,
    0xffff0100,
}};
Lay3 data_ov006_02137a84 = {{
    0x81f040f8,
    0xffff1144,
}};
Lay4 data_ov006_02137a7c = {{
    0x41f800f8,
    0xffff111d,
}};
Lay5 sSmartballPushSwitchSprites = {
    &data_ov006_02137a94,
    &data_ov006_02137a8c,
    &data_ov006_02137a84,
};
Lay6 data_ov006_02137ab8 = {{
    0x81f000f8,
    0x0000600a,
    0x81f900e4,
    0xffff7127,
}};
Lay7 data_ov006_02137ac8 = {{
    0x81f000f8,
    0x0000600a,
    0x81ef00eb,
    0xffff70ab,
}};
Lay8 data_ov006_02137aa8 = {{
    0x81f000f8,
    0x0000600a,
    0x81fd00e4,
    0xffff712b,
}};
Lay9 data_ov006_02137ad8 = {{
    0x81f000f8,
    0x0000600a,
    0x81ef00ed,
    0xffff70a7,
}};
Lay10 sSoundWinSpriteBSprites = {
    &data_ov006_02137ad8,
    &data_ov006_02137ac8,
    &data_ov006_02137ab8,
    &data_ov006_02137aa8,
};

#pragma section sec_data_gap31 end
