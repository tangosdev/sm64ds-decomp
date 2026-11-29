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
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_021373dc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136eac[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136ea4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136e94[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02137124[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_021371f4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136e8c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136e5c[];

Lay0 data_ov006_021373dc = {
    &data_ov006_02136eac[0], &data_ov006_02136ea4[0], &data_ov006_02136e94[0],
    &data_ov006_02137124[0], &data_ov006_021371f4[0], &data_ov006_02136e8c[0],
    &data_ov006_02136e5c[0],
};

#pragma section sec_data_gap24 end
