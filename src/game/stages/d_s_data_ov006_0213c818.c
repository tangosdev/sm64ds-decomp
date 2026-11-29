#include "types.h"

#pragma define_section sec_data_gap54 ".data.gap54"                                                \
                                      ".data.gap54"                                                \
                                      ".data.gap54" far_data
#pragma section sec_data_gap54 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213c818;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213c6d4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213c7bc[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213c7e4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213c804[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213c82c[];

Lay0 data_ov006_0213c818 = {
    &data_ov006_0213c6d4[0], &data_ov006_0213c7bc[0], &data_ov006_0213c7e4[0],
    &data_ov006_0213c804[0], &data_ov006_0213c82c[0],
};

#pragma section sec_data_gap54 end
