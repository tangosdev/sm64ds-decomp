#include "types.h"

#pragma define_section sec_data_gap24 ".data.gap24"                                                \
                                      ".data.gap24"                                                \
                                      ".data.gap24" far_data
#pragma section sec_data_gap24 begin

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
    void *f028;
    void *f02c;
    void *f030;
    void *f034;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sMgTextSpritesEnglish;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136eec[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136edc[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136f64[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136fd4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136ee4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136f5c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136efc[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136f1c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_021371c4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136ec4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02137274[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136ecc[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136f04[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136ef4[];

Lay0 sMgTextSpritesEnglish = {
    &data_ov006_02136eec[0], &data_ov006_02136edc[0], &data_ov006_02136f64[0],
    &data_ov006_02136fd4[0], &data_ov006_02136ee4[0], &data_ov006_02136f5c[0],
    &data_ov006_02136efc[0], &data_ov006_02136f1c[0], &data_ov006_021371c4[0],
    &data_ov006_02136ec4[0], &data_ov006_02137274[0], &data_ov006_02136ecc[0],
    &data_ov006_02136f04[0], &data_ov006_02136ef4[0],
};

#pragma section sec_data_gap24 end
