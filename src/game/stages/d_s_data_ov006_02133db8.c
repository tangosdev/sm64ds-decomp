#include "types.h"

#pragma define_section sec_data_gap4 ".data.gap4"                                                  \
                                     ".data.gap4"                                                  \
                                     ".data.gap4" far_data
#pragma section sec_data_gap4 begin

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
    u32 w[2];
} Lay5;
typedef struct {
    u32 w[2];
} Lay6;
typedef struct {
    u32 w[2];
} Lay7;
typedef struct {
    u32 w[2];
} Lay8;
typedef struct {
    u32 w[2];
} Lay9;
typedef struct {
    u32 w[2];
} Lay10;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay11;
typedef struct {
    u32 w[8];
} Lay12;
typedef struct {
    u32 w[12];
} Lay13;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02133db8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02133dc0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02133e08;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02133e00;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_02133df8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov006_02133df0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov006_02133de8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_ov006_02133de0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 data_ov006_02133dd8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 data_ov006_02133dd0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay10 data_ov006_02133dc8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay11 sPachinkoFxSpritesA;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay12 data_ov006_02133e1c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay13 data_ov006_02133e3c;

Lay0 data_ov006_02133db8 = {{
    0x81f880ec,
    0xffff0000,
}};
Lay1 data_ov006_02133dc0 = {{
    0x81f880ec,
    0xffff0002,
}};
Lay2 data_ov006_02133e08 = {{
    0x41f800f8,
    0xffff51c4,
}};
Lay3 data_ov006_02133e00 = {{
    0x81f880ec,
    0xffff0084,
}};
Lay4 data_ov006_02133df8 = {{
    0x81f880ec,
    0xffff0086,
}};
Lay5 data_ov006_02133df0 = {{
    0x81f880ec,
    0xffff0004,
}};
Lay6 data_ov006_02133de8 = {{
    0x81f880ec,
    0xffff0006,
}};
Lay7 data_ov006_02133de0 = {{
    0x81f880ec,
    0xffff3084,
}};
Lay8 data_ov006_02133dd8 = {{
    0x81f880ec,
    0xffff3086,
}};
Lay9 data_ov006_02133dd0 = {{
    0x81f880ec,
    0xffff0082,
}};
Lay10 data_ov006_02133dc8 = {{
    0x81f880ec,
    0xffff0080,
}};
Lay11 sPachinkoFxSpritesA = {
    &data_ov006_02133e08,
    &data_ov006_02133e3c,
    &data_ov006_02133e1c,
};
Lay12 data_ov006_02133e1c = {{
    0x01f600f5,
    0x00005185,
    0x000300f5,
    0x00005186,
    0x00030002,
    0x000051a7,
    0x31f60002,
    0xffff5186,
}};
Lay13 data_ov006_02133e3c = {{
    0x01f780f6,
    0x00005144,
    0x11f800f6,
    0x00005145,
    0x01fd40f7,
    0x00005146,
    0x000300fd,
    0x00005165,
    0x01fa4001,
    0x000051a5,
    0x01f680fa,
    0xffff5184,
}};

#pragma section sec_data_gap4 end
