#include "types.h"

#pragma define_section sec_data_gap22 ".data.gap22"                                                \
                                      ".data.gap22"                                                \
                                      ".data.gap22" far_data
#pragma section sec_data_gap22 begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[4];
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay2;
typedef struct {
    u32 w[6];
} Lay3;
typedef struct {
    u32 w[8];
} Lay4;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02136d38;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02136d50;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sPanelCursorSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02136d60;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_02136d78;

Lay0 data_ov006_02136d38 = {{
    0xd1f080e0,
    0xffff001c,
}};
Lay1 data_ov006_02136d50 = {{
    0x41f900e1,
    0x00000016,
    0xd1f080e0,
    0xffff001c,
}};
Lay2 sPanelCursorSprites = {
    &data_ov006_02136d38,
    &data_ov006_02136d50,
    &data_ov006_02136d60,
    &data_ov006_02136d78,
};
Lay3 data_ov006_02136d60 = {{
    0x41f900f0,
    0x00000016,
    0x41f900e1,
    0x00000016,
    0xd1f080e0,
    0xffff001c,
}};
Lay4 data_ov006_02136d78 = {{
    0x41f900ff,
    0x00000016,
    0x41f900f0,
    0x00000016,
    0x41f900e1,
    0x00000016,
    0xd1f080e0,
    0xffff001c,
}};

#pragma section sec_data_gap22 end
