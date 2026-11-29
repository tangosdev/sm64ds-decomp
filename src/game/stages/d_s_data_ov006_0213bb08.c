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
extern Lay0 sBomroomBombFrameTimes;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213b9b4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213b9c0[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213b9cc[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213b9d4[];

Lay0 sBomroomBombFrameTimes = {
    &data_ov006_0213b9b4[0],
    &data_ov006_0213b9c0[0],
    &data_ov006_0213b9cc[0],
    &data_ov006_0213b9d4[0],
};

#pragma section sec_data_w13b814 end
