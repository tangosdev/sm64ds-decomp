#include "types.h"

#pragma define_section sec_data_gap38 ".data.gap38"                                                \
                                      ".data.gap38"                                                \
                                      ".data.gap38" far_data
#pragma section sec_data_gap38 begin

typedef struct {
    u32 w[4];
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay1;
typedef struct {
    u32 w[6];
} Lay2;
typedef struct {
    u32 w[6];
} Lay3;
typedef struct {
    u32 w[6];
} Lay4;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213a380;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sAmidaBoardAnimSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_0213a3a0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_0213a3b8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_0213a3d0;

Lay0 data_ov006_0213a380 = {{
    0x81ef00e0,
    0x00003000,
    0x81f04000,
    0xffff205a,
}};
Lay1 sAmidaBoardAnimSprites = {
    &data_ov006_0213a380,
    &data_ov006_0213a3b8,
    &data_ov006_0213a3a0,
    &data_ov006_0213a3d0,
};
Lay2 data_ov006_0213a3a0 = {{
    0x81eb00e0,
    0x00003009,
    0x400b80e0,
    0x0000300d,
    0x81f04000,
    0xffff205a,
}};
Lay3 data_ov006_0213a3b8 = {{
    0x81eb00e0,
    0x00003004,
    0x400b80e0,
    0x00003008,
    0x81f04000,
    0xffff205a,
}};
Lay4 data_ov006_0213a3d0 = {{
    0x81ec00e0,
    0x0000300e,
    0x400c80e0,
    0x00003012,
    0x81f04000,
    0xffff205a,
}};

#pragma section sec_data_gap38 end
