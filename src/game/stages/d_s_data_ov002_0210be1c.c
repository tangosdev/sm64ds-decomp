#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay0;
typedef struct {
    u32 w[8];
} Lay1;
typedef struct {
    u32 w[20];
} Lay2;
typedef struct {
    u32 w[22];
} Lay3;
typedef struct {
    u32 w[24];
} Lay4;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov002_0210be1c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov002_0210be2c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov002_0210be4c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov002_0210be9c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov002_0210bef4;

Lay0 data_ov002_0210be1c = {
    &data_ov002_0210be2c,
    &data_ov002_0210be9c,
    &data_ov002_0210bef4,
    &data_ov002_0210be4c,
};
Lay1 data_ov002_0210be2c = {{
    0xc1dd44eb,
    0x00000017,
    0x401d84eb,
    0x0000001f,
    0x41dd440b,
    0x00000097,
    0x41fd440b,
    0xffff009b,
}};
Lay2 data_ov002_0210be4c = {{
    0xc1a404d4, 0x00000000, 0xc1e404d4, 0x00000008, 0xc02484d4, 0x00000010, 0x804484d4,
    0x00000014, 0x405484d4, 0x00000016, 0x804484f4, 0x00000094, 0x405484f4, 0x00000096,
    0x81e44414, 0x00000108, 0x80044414, 0x0000010c, 0x80244414, 0xffff0110,
}};
Lay3 data_ov002_0210be9c = {{
    0xc1e844e4, 0x000000b7, 0x402884e4, 0x000000bf, 0x81e84404, 0x00000137, 0x80084404, 0x0000013b,
    0x00288404, 0x0000013f, 0x41e84414, 0x00000177, 0x40084414, 0x0000017b, 0x00280414, 0x0000017f,
    0x81d084fc, 0x00000114, 0x41e084fc, 0x00000116, 0x01e004f4, 0xffff00f6,
}};
Lay4 data_ov002_0210bef4 = {{
    0xc1c444e0, 0x00000140, 0x800404e0, 0x00000148, 0x802484e0, 0x0000014c, 0x403484e0, 0x0000014e,
    0x81c44400, 0x000001c0, 0x81e44400, 0x000001c4, 0x80044400, 0x000001c8, 0x40240400, 0x000001cc,
    0x00348400, 0x000001ce, 0x81dc4410, 0x000001d6, 0x81fc4410, 0x000001da, 0x401c0410, 0xffff01de,
}};

#pragma section sec_data_w10bb7c end
