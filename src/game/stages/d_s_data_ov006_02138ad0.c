#include "types.h"

#pragma define_section sec_data_gap32 ".data.gap32"                                                \
                                      ".data.gap32"                                                \
                                      ".data.gap32" far_data
#pragma section sec_data_gap32 begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
} Lay2;
typedef struct {
    u32 w[12];
} Lay3;
typedef struct {
    u32 w[14];
} Lay4;
typedef struct {
    u32 w[14];
} Lay5;
typedef struct {
    u32 w[14];
} Lay6;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02138ad0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02138ad8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02138ae0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02138af8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_02138b28;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov006_02138b60;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov006_02138b98;

Lay0 data_ov006_02138ad0 = {{
    0x81f000f0,
    0xffff7004,
}};
Lay1 data_ov006_02138ad8 = {{
    0x41f800f8,
    0xffff71da,
}};
Lay2 data_ov006_02138ae0 = {
    &data_ov006_02138ad8, &data_ov006_02138af8, &data_ov006_02138b60,
    &data_ov006_02138b98, &data_ov006_02138b28, &data_ov006_02138ad0,
};
Lay3 data_ov006_02138af8 = {{
    0x01e840fd,
    0x000061fc,
    0x01f840fd,
    0x000061fd,
    0x000840fd,
    0x000061fe,
    0x41ed00f8,
    0x000071da,
    0x41f800f8,
    0x000071da,
    0x400300f8,
    0xffff71da,
}};
Lay4 data_ov006_02138b28 = {{
    0x41f800f8,
    0x0000719e,
    0x01e840fd,
    0x000061fc,
    0x01f840fd,
    0x000061fd,
    0x000840fd,
    0x000061fe,
    0x41ed00f8,
    0x000071da,
    0x41f800f8,
    0x000071da,
    0x400300f8,
    0xffff71da,
}};
Lay5 data_ov006_02138b60 = {{
    0x41f800f8,
    0x0000719a,
    0x01e840fd,
    0x000061fc,
    0x01f840fd,
    0x000061fd,
    0x000840fd,
    0x000061fe,
    0x41ed00f8,
    0x000071da,
    0x41f800f8,
    0x000071da,
    0x400300f8,
    0xffff71da,
}};
Lay6 data_ov006_02138b98 = {{
    0x41f800f8,
    0x0000719c,
    0x01e840fd,
    0x000061fc,
    0x01f840fd,
    0x000061fd,
    0x000840fd,
    0x000061fe,
    0x41ed00f8,
    0x000071da,
    0x41f800f8,
    0x000071da,
    0x400300f8,
    0xffff71da,
}};

#pragma section sec_data_gap32 end
