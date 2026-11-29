#include "types.h"

#pragma define_section sec_data_gap24 ".data.gap24"                                                \
                                      ".data.gap24"                                                \
                                      ".data.gap24" far_data
#pragma section sec_data_gap24 begin

typedef struct {
    void *f000;
    void *f004;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
    void *f018;
} Lay2;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
    void *f018;
    void *f01c;
    void *f020;
    void *f024;
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213744c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sMgTextSpritesItalian;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02137468;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02137484;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02137074[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213706c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136fa4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136f94[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136f8c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136f7c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02137164[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02137184[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136f4c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136eb4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136f24[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213700c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02137294[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136fb4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136fac[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136ed4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213708c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136ebc[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136f14[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02137134[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213720c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136e74[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136fdc[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136f54[];

Lay0 data_ov006_0213744c = {
    &data_ov006_02137074[0],
    &data_ov006_0213706c[0],
};
Lay1 sMgTextSpritesItalian = {
    &data_ov006_02136fa4[0], &data_ov006_02136f94[0], &data_ov006_02136f8c[0],
    &data_ov006_02136f7c[0], &data_ov006_02137164[0],
};
Lay2 data_ov006_02137468 = {
    &data_ov006_02137184[0], &data_ov006_02136f4c[0], &data_ov006_02136eb4[0],
    &data_ov006_02136f24[0], &data_ov006_0213700c[0], &data_ov006_02137294[0],
    &data_ov006_02136fb4[0],
};
Lay3 data_ov006_02137484 = {
    &data_ov006_02136fac[0], &data_ov006_02136ed4[0], &data_ov006_0213708c[0],
    &data_ov006_02136ebc[0], &data_ov006_02136f14[0], &data_ov006_02137134[0],
    &data_ov006_0213720c[0], &data_ov006_02136e74[0], &data_ov006_02136fdc[0],
    &data_ov006_02136f54[0],
};

#pragma section sec_data_gap24 end
