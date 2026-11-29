#include "types.h"

#pragma define_section sec_data_gap18 ".data.gap18"                                                \
                                      ".data.gap18"                                                \
                                      ".data.gap18" far_data
#pragma section sec_data_gap18 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02134fdc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02134ff8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02134fe8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02135008[];

Lay0 data_ov006_02134fdc = {
    &data_ov006_02134ff8[0],
    &data_ov006_02134fe8[0],
    &data_ov006_02135008[0],
};

#pragma section sec_data_gap18 end
