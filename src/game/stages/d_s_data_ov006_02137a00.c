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
    void *f000;
    void *f004;
    void *f008;
} Lay2;
typedef struct {
    u32 w[4];
} Lay3;
typedef struct {
    u32 w[4];
} Lay4;
typedef struct {
    u32 w[4];
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSmartballSlotReelLowerSprite;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02137a04;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sSmartballMarkerSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02137a18;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_02137a28;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov006_02137a38;

Lay0 sSmartballSlotReelLowerSprite = {
    &data_ov006_02137a04,
};
Lay1 data_ov006_02137a04 = {{
    0x41f800f8,
    0xffff5116,
}};
Lay2 sSmartballMarkerSprites = {
    &data_ov006_02137a28,
    &data_ov006_02137a18,
    &data_ov006_02137a38,
};
Lay3 data_ov006_02137a18 = {{
    0x41f800f8,
    0x00005198,
    0x41f800f8,
    0xffff214c,
}};
Lay4 data_ov006_02137a28 = {{
    0x41f800f8,
    0x00005158,
    0x41f800f8,
    0xffff214c,
}};
Lay5 data_ov006_02137a38 = {{
    0x41f800f8,
    0x000071d8,
    0x41f800f8,
    0xffff214c,
}};

#pragma section sec_data_gap31 end
