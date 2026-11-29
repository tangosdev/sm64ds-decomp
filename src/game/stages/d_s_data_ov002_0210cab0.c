#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;
typedef struct {
    u32 w[2];
} Lay2;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov002_0210cac0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov002_0210cab8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov002_0210cab0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZN3OAM15MM_VS_CAP_ICONSE;

Lay0 data_ov002_0210cac0 = {{
    0x41f800f8,
    0xffffe140,
}};
Lay1 data_ov002_0210cab8 = {{
    0x41f800f8,
    0xffffe142,
}};
Lay2 data_ov002_0210cab0 = {{
    0x41f800f8,
    0xfffff144,
}};
Lay3 _ZN3OAM15MM_VS_CAP_ICONSE = {
    &data_ov002_0210cac0,
    &data_ov002_0210cab8,
    &data_ov002_0210cab0,
};

#pragma section sec_data_w10bb7c end
