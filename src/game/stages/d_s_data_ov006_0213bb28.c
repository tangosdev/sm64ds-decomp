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
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sBomroomBombLitSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213b9b0[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213b9d0[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213b9b8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213b9e4[];

Lay0 sBomroomBombLitSprites = {
    &data_ov006_0213b9b0[0],
    &data_ov006_0213b9d0[0],
    &data_ov006_0213b9b8[0],
    &data_ov006_0213b9e4[0],
};

#pragma section sec_data_w13b814 end
