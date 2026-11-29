#include "types.h"

#pragma define_section sec_data_gap33 ".data.gap33"                                                \
                                      ".data.gap33"                                                \
                                      ".data.gap33" far_data
#pragma section sec_data_gap33 begin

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
    u32 w[2];
} Lay5;
typedef struct {
    u32 w[2];
} Lay6;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay7;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSnowballBallSprite;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02139c5c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02139c54;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02139c4c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_02139c44;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov006_02139c3c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov006_02139c64;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 sSnowballBitSprites;

Lay0 sSnowballBallSprite = {
    &data_ov006_02139c3c,
};
Lay1 data_ov006_02139c5c = {{
    0x01fc00fc,
    0xffff0081,
}};
Lay2 data_ov006_02139c54 = {{
    0x01fc00fc,
    0xffff0082,
}};
Lay3 data_ov006_02139c4c = {{
    0x01fc00fc,
    0xffff0083,
}};
Lay4 data_ov006_02139c44 = {{
    0x01fc00fc,
    0xffff0084,
}};
Lay5 data_ov006_02139c3c = {{
    0x81f000f0,
    0xffff2000,
}};
Lay6 data_ov006_02139c64 = {{
    0x01fc00fc,
    0xffff0080,
}};
Lay7 sSnowballBitSprites = {
    &data_ov006_02139c64, &data_ov006_02139c5c, &data_ov006_02139c54,
    &data_ov006_02139c4c, &data_ov006_02139c44,
};

#pragma section sec_data_gap33 end
