#include "types.h"

#pragma define_section sec_data_w13b814 ".data.w13b814"                                            \
                                        ".data.w13b814"                                            \
                                        ".data.w13b814" far_data
#pragma section sec_data_w13b814 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sCardPayoutHighlightSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_021369ec[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_021369b0[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02136974[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213509c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02135018[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02134fdc[];

Lay0 sCardPayoutHighlightSprites = {
    &data_ov006_021369ec[0], &data_ov006_021369b0[0], &data_ov006_02136974[0],
    &data_ov006_0213509c[0], &data_ov006_02135018[0], &data_ov006_02134fdc[0],
};

#pragma section sec_data_w13b814 end
