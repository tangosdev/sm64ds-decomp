#include "types.h"

#pragma define_section sec_data_gap42 ".data.gap42"                                                \
                                      ".data.gap42"                                                \
                                      ".data.gap42" far_data
#pragma section sec_data_gap42 begin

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
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213ab8c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0213ab84;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_0213ab7c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_0213ab74;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_0213ab6c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 sFlowerFaceSprites;

Lay0 data_ov006_0213ab8c = {{
    0xc1e000e0,
    0xffff0100,
}};
Lay1 data_ov006_0213ab84 = {{
    0xc1e000e0,
    0xffff0108,
}};
Lay2 data_ov006_0213ab7c = {{
    0xc1e000e0,
    0xffff0110,
}};
Lay3 data_ov006_0213ab74 = {{
    0xc1e000e0,
    0xffff1118,
}};
Lay4 data_ov006_0213ab6c = {{
    0xc1d800e0,
    0xffff1018,
}};
Lay5 sFlowerFaceSprites = {
    &data_ov006_0213ab8c, &data_ov006_0213ab84, &data_ov006_0213ab7c,
    &data_ov006_0213ab74, &data_ov006_0213ab6c,
};

#pragma section sec_data_gap42 end
