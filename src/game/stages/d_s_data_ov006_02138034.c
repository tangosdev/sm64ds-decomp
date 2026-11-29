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
    u32 w[2];
} Lay2;
typedef struct {
    u32 w[2];
} Lay3;
typedef struct {
    u32 w[2];
} Lay4;
typedef struct {
    u32 w[2];
} Lay5;
typedef struct {
    u32 w[2];
} Lay6;
typedef struct {
    u32 w[2];
} Lay7;
typedef struct {
    u32 w[2];
} Lay8;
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
} Lay9;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02138074;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0213806c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02138064;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_0213805c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_02138054;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov006_0213804c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov006_02138044;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_ov006_0213803c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 data_ov006_02138034;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 sSmartballCellRowSprites;

Lay0 data_ov006_02138074 = {{
    0x41f800f8,
    0xffff7198,
}};
Lay1 data_ov006_0213806c = {{
    0x41f800f8,
    0xffff719a,
}};
Lay2 data_ov006_02138064 = {{
    0x41f800f8,
    0xffff719c,
}};
Lay3 data_ov006_0213805c = {{
    0x41f800f8,
    0xffff719e,
}};
Lay4 data_ov006_02138054 = {{
    0x41f800f8,
    0xffff7158,
}};
Lay5 data_ov006_0213804c = {{
    0x41f800f8,
    0xffff715a,
}};
Lay6 data_ov006_02138044 = {{
    0x41f800f8,
    0xffff715c,
}};
Lay7 data_ov006_0213803c = {{
    0x41f800f8,
    0xffff715e,
}};
Lay8 data_ov006_02138034 = {{
    0x41f800f8,
    0xffff71d8,
}};
Lay9 sSmartballCellRowSprites = {
    &data_ov006_02138074, &data_ov006_0213806c, &data_ov006_02138064,
    &data_ov006_0213805c, &data_ov006_02138054, &data_ov006_0213804c,
    &data_ov006_02138044, &data_ov006_0213803c, &data_ov006_02138034,
};

#pragma section sec_data_gap31 end
