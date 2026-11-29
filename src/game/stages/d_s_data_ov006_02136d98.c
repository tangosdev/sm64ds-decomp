#include "types.h"

#pragma define_section sec_data_gap22 ".data.gap22"                                                \
                                      ".data.gap22"                                                \
                                      ".data.gap22" far_data
#pragma section sec_data_gap22 begin

typedef struct {
    u32 w[4];
} Lay0;
typedef struct {
    u32 w[4];
} Lay1;
typedef struct {
    u32 w[4];
} Lay2;
typedef struct {
    u32 w[4];
} Lay3;
typedef struct {
    u32 w[4];
} Lay4;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02136dd8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02136dc8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02136db8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02136da8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_02136d98;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov006_02136de8;

Lay0 data_ov006_02136dd8 = {{
    0x41f800f0,
    0x0000000d,
    0xc1f080e0,
    0xffff001c,
}};
Lay1 data_ov006_02136dc8 = {{
    0x01fc80f0,
    0x0000000f,
    0xc1f080e0,
    0xffff001c,
}};
Lay2 data_ov006_02136db8 = {{
    0x41f800f0,
    0x00000010,
    0xc1f080e0,
    0xffff001c,
}};
Lay3 data_ov006_02136da8 = {{
    0x41f800f0,
    0x00000012,
    0xc1f080e0,
    0xffff001c,
}};
Lay4 data_ov006_02136d98 = {{
    0x41f800f0,
    0x00000014,
    0xc1f080e0,
    0xffff001c,
}};
Lay5 data_ov006_02136de8 = {
    &data_ov006_02136dd8, &data_ov006_02136dc8, &data_ov006_02136db8,
    &data_ov006_02136da8, &data_ov006_02136d98,
};

#pragma section sec_data_gap22 end
