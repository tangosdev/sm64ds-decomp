#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[1];
} Lay1;
typedef struct {
    u32 w[1];
} Lay2;
typedef struct {
    u32 w[1];
} Lay3;
typedef struct {
    u32 w[1];
} Lay4;
typedef struct {
    u32 w[1];
} Lay5;
typedef struct {
    u32 w[1];
} Lay6;
typedef struct {
    u32 w[2];
} Lay7;
typedef struct {
    u32 w[2];
} Lay8;
typedef struct {
    u32 w[3];
} Lay9;
typedef struct {
    u32 w[3];
} Lay10;
typedef struct {
    u32 w[3];
} Lay11;
typedef struct {
    u32 f000;
    void *f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay12;
typedef struct {
    u32 w[16];
} Lay13;
typedef struct {
    u32 w[16];
} Lay14;
typedef struct {
    u32 w[30];
} Lay15;

/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay0 data_ov006_0212e05c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay1 data_ov006_0212e054;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay2 sTrmp2IntroToX;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay3 sTrmpStartTouchX;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay4 sTrmp2IntroFromX;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay5 sTrmpStartTouchY;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay6 sTrmpIntroFromX;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay7 sTrmpLineDiffuse;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay8 sTrmpLineAmbient;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay9 sTrmpItemHitWidths;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay10 sTrmpItemPatrolLimits;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay11 sTrmpItemPatrolSpeed;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay12 data_ov006_0212e094;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay13 sTrmpLineTexCoords;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay14 sTrmpLineFlexWeights;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay15 data_ov006_0212e130;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213b314[];

const Lay0 data_ov006_0212e05c = {{
    0x00001000,
}};
const Lay1 data_ov006_0212e054 = {{
    0x00000000,
}};
const Lay2 sTrmp2IntroToX = {{
    0x00000010,
}};
const Lay3 sTrmpStartTouchX = {{
    0x00000018,
}};
const Lay4 sTrmp2IntroFromX = {{
    0x000000f0,
}};
const Lay5 sTrmpStartTouchY = {{
    0x000000b0,
}};
const Lay6 sTrmpIntroFromX = {{
    0x000000e8,
}};
const Lay7 sTrmpLineDiffuse = {{
    0x13ff7fff,
    0x0000011f,
}};
const Lay8 sTrmpLineAmbient = {{
    0x018c3def,
    0x0000318c,
}};
const Lay9 sTrmpItemHitWidths = {{
    0x00016000,
    0x00020000,
    0x00030000,
}};
const Lay10 sTrmpItemPatrolLimits = {{
    0x00048000,
    0x00040000,
    0x00038000,
}};
const Lay11 sTrmpItemPatrolSpeed = {{
    0x00001200,
    0x00001000,
    0x00000e00,
}};
const Lay12 data_ov006_0212e094 = {
    0x0000ffff, &data_ov006_0213b314[0], 0x00000001, 0x00000001, 0x00000001, 0x0000001e, 0x00000001,
};
const Lay13 sTrmpLineTexCoords = {{
    0x00000000,
    0x00000155,
    0x000002aa,
    0x000003ff,
    0x01550000,
    0x01550155,
    0x015502aa,
    0x015503ff,
    0x02aa0000,
    0x02aa0155,
    0x02aa02aa,
    0x02aa03ff,
    0x03ff0000,
    0x03ff0155,
    0x03ff02aa,
    0x03ff03ff,
}};
const Lay14 sTrmpLineFlexWeights = {{
    0x00000000,
    0x00006000,
    0x00006000,
    0x00000000,
    0x00006000,
    0x00009000,
    0x00009000,
    0x00006000,
    0x00006000,
    0x00009000,
    0x00009000,
    0x00006000,
    0x00000000,
    0x00006000,
    0x00006000,
    0x00000000,
}};
const Lay15 data_ov006_0212e130 = {{
    0x00000000, 0x00000111, 0x00000222, 0x00000333, 0x00000444, 0x00000555, 0x00000666, 0x00000777,
    0x00000889, 0x0000099a, 0x00000aab, 0x00000bbc, 0x00000ccd, 0x00000dde, 0x00000eef, 0x00001000,
    0x00001111, 0x00001222, 0x00001333, 0x00001444, 0x00001555, 0x00001666, 0x00001777, 0x00001889,
    0x0000199a, 0x00001aab, 0x00001bbc, 0x00001ccd, 0x00001dde, 0x00001eef,
}};
