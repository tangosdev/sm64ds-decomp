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
extern Lay0 sBomroomBombSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213b9ac[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213b9c8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213b9c4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213b9dc[];

Lay0 sBomroomBombSprites = {
    &data_ov006_0213b9ac[0],
    &data_ov006_0213b9c8[0],
    &data_ov006_0213b9c4[0],
    &data_ov006_0213b9dc[0],
};

#pragma section sec_data_w13b814 end
