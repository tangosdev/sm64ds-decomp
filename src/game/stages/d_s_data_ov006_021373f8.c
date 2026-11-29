#include "types.h"

#pragma define_section sec_data_gap24 ".data.gap24"                                                \
                                      ".data.gap24"                                                \
                                      ".data.gap24" far_data
#pragma section sec_data_gap24 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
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
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_021373f8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sMgTextSpritesSpanish;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02137414;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02137430;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136e44[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136e64[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136e6c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136e4c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_021370fc[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02137144[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02137154[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_021370e4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_021370dc[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_021370d4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_021370cc[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_021372b4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_021370bc[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_021370b4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_021370ac[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_021370a4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213709c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02137094[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02137174[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213723c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213707c[];

Lay0 data_ov006_021373f8 = {
    &data_ov006_02136e44[0],
};
Lay1 sMgTextSpritesSpanish = {
    &data_ov006_02136e64[0], &data_ov006_02136e6c[0], &data_ov006_02136e4c[0],
    &data_ov006_021370fc[0], &data_ov006_02137144[0], &data_ov006_02137154[0],
};
Lay2 data_ov006_02137414 = {
    &data_ov006_021370e4[0], &data_ov006_021370dc[0], &data_ov006_021370d4[0],
    &data_ov006_021370cc[0], &data_ov006_021372b4[0], &data_ov006_021370bc[0],
    &data_ov006_021370b4[0],
};
Lay3 data_ov006_02137430 = {
    &data_ov006_021370ac[0], &data_ov006_021370a4[0], &data_ov006_0213709c[0],
    &data_ov006_02137094[0], &data_ov006_02137174[0], &data_ov006_0213723c[0],
    &data_ov006_0213707c[0],
};

#pragma section sec_data_gap24 end
