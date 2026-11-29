#include "types.h"

#pragma define_section sec_data_gap31 ".data.gap31"                                                \
                                      ".data.gap31"                                                \
                                      ".data.gap31" far_data
#pragma section sec_data_gap31 begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[2];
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
    u32 w[4];
} Lay5;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
    void *f018;
    void *f01c;
    void *f020;
    void *f024;
} Lay6;
typedef struct {
    u32 w[20];
} Lay7;
typedef struct {
    u32 w[20];
} Lay8;
typedef struct {
    u32 w[60];
} Lay9;
typedef struct {
    u32 w[60];
} Lay10;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_021376a4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0213769c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_021376ac;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_021376bc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_021376dc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov006_021376cc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 sRouletteStripSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_ov006_02137764;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 data_ov006_02137714;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 data_ov006_021377b4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay10 data_ov006_021378a4;

Lay0 data_ov006_021376a4 = {{
    0x81f000f0,
    0xffff10a1,
}};
Lay1 data_ov006_0213769c = {{
    0x81f000f0,
    0xffff00a1,
}};
Lay2 data_ov006_021376ac = {{
    0x41fc80ec,
    0x000010a0,
    0x01fc000c,
    0xffff1120,
}};
Lay3 data_ov006_021376bc = {{
    0x41e840fc,
    0x00001046,
    0x000840fc,
    0xffff104a,
}};
Lay4 data_ov006_021376dc = {{
    0x41fc80ec,
    0x000000a0,
    0x01fc000c,
    0xffff0120,
}};
Lay5 data_ov006_021376cc = {{
    0x41e840fc,
    0x00000046,
    0x000840fc,
    0xffff004a,
}};
Lay6 sRouletteStripSprites = {
    &data_ov006_02137714, &data_ov006_02137764, &data_ov006_021376cc, &data_ov006_021376bc,
    &data_ov006_021376dc, &data_ov006_021376ac, &data_ov006_0213769c, &data_ov006_021376a4,
    &data_ov006_021377b4, &data_ov006_021378a4,
};
Lay7 data_ov006_02137764 = {{
    0x01e400e8, 0x00001066, 0x41e480f0, 0x000010a0, 0x21e40010, 0x00001066, 0x41ec40e8,
    0x00001046, 0x41ec4010, 0x00001046, 0x101400e8, 0x00001066, 0x501480f0, 0x000010a0,
    0x30140010, 0x00001066, 0x000c00e8, 0x00001046, 0x000c0010, 0xffff1046,
}};
Lay8 data_ov006_02137714 = {{
    0x01e400e8, 0x00000066, 0x41e480f0, 0x000000a0, 0x21e40010, 0x00000066, 0x41ec40e8,
    0x00000046, 0x41ec4010, 0x00000046, 0x101400e8, 0x00000066, 0x501480f0, 0x000000a0,
    0x30140010, 0x00000066, 0x000c00e8, 0x00000046, 0x000c0010, 0xffff0046,
}};
Lay9 data_ov006_021377b4 = {{
    0x01a400d4, 0x00000066, 0x41ac40d4, 0x00000046, 0x01cc40d4, 0x0000004a, 0x41dc40d4, 0x00000046,
    0x01fc40d4, 0x0000004a, 0x400c40d4, 0x00000046, 0x002c40d4, 0x0000004a, 0x003c40d4, 0x0000004a,
    0x105400d4, 0x00000066, 0x004c00d4, 0x00000046, 0x41a480dc, 0x000000a0, 0x41a480fc, 0x000000a0,
    0x21a40024, 0x00000066, 0x61ac4024, 0x00000046, 0x21cc4024, 0x0000004a, 0x61dc4024, 0x00000046,
    0x21fc4024, 0x0000004a, 0x600c4024, 0x00000046, 0x202c4024, 0x0000004a, 0x203c4024, 0x0000004a,
    0x30540024, 0x00000066, 0x204c0024, 0x00000046, 0x405480dc, 0x000000a0, 0x405480fc, 0x000000a0,
    0x01a4001c, 0x000000a0, 0x0054001c, 0x000000a0, 0x01a400d4, 0x00000066, 0x41ac40d4, 0x00000046,
    0x01cc40d4, 0x0000004a, 0x41dc40d4, 0xffff0046,
}};
Lay10 data_ov006_021378a4 = {{
    0x01a400d4, 0x00001066, 0x41ac40d4, 0x00001046, 0x01cc40d4, 0x0000104a, 0x41dc40d4, 0x00001046,
    0x01fc40d4, 0x0000104a, 0x400c40d4, 0x00001046, 0x002c40d4, 0x0000104a, 0x003c40d4, 0x0000104a,
    0x105400d4, 0x00001066, 0x004c00d4, 0x00001046, 0x41a480dc, 0x000010a0, 0x41a480fc, 0x000010a0,
    0x21a40024, 0x00001066, 0x61ac4024, 0x00001046, 0x21cc4024, 0x0000104a, 0x61dc4024, 0x00001046,
    0x21fc4024, 0x0000104a, 0x600c4024, 0x00001046, 0x202c4024, 0x0000104a, 0x203c4024, 0x0000104a,
    0x30540024, 0x00001066, 0x204c0024, 0x00001046, 0x405480dc, 0x000010a0, 0x405480fc, 0x000010a0,
    0x01a4001c, 0x000010a0, 0x0054001c, 0x000010a0, 0x01a400d4, 0x00001066, 0x41ac40d4, 0x00001046,
    0x01cc40d4, 0x0000104a, 0x41dc40d4, 0xffff1046,
}};

#pragma section sec_data_gap31 end
