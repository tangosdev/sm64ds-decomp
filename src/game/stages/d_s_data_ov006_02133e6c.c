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
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay2;
typedef struct {
    u32 w[8];
} Lay3;
typedef struct {
    u32 w[8];
} Lay4;
typedef struct {
    u32 w[12];
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02133e6c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02133e74;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sPachinkoFxSpritesB;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02133e90;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_02133eb0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov006_02133ed0;

Lay0 data_ov006_02133e6c = {{
    0x41f800f9,
    0xffff5140,
}};
Lay1 data_ov006_02133e74 = {{
    0x81f000f0,
    0xffff5180,
}};
Lay2 sPachinkoFxSpritesB = {
    &data_ov006_02133e6c, &data_ov006_02133e90, &data_ov006_02133e74,
    &data_ov006_02133ed0, &data_ov006_02133eb0,
};
Lay3 data_ov006_02133e90 = {{
    0x41f000f0,
    0x00005142,
    0x61f00000,
    0x00005142,
    0x500000f0,
    0x00005142,
    0x70000000,
    0xffff5142,
}};
Lay4 data_ov006_02133eb0 = {{
    0x01f000f0,
    0x00005185,
    0x000000f0,
    0x00005166,
    0x000800f0,
    0x00005186,
    0x00080008,
    0xffff51a7,
}};
Lay5 data_ov006_02133ed0 = {{
    0x01f080f0,
    0x00005144,
    0x01f08000,
    0x00005184,
    0x01f800f0,
    0x00005145,
    0x000040f0,
    0x00005146,
    0x000800f8,
    0x00005165,
    0x00004008,
    0xffff51a5,
}};

#pragma section sec_data_gap4 end
