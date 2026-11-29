#include "types.h"

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[6];
} Lay1;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay2;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    void *f020;
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_HS_STAR;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov031_0211192c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_HS_Y_STAR;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 g_profile_HS_B_STAR;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z36daObjHsBillboard_c_classInit_HS_STARv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z38daObjHsBillboard_c_classInit_HS_Y_STARv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z38daObjHsBillboard_c_classInit_HS_B_STARv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI18daObjHsBillboard_c[];

Lay0 g_profile_HS_STAR = {
    &_Z36daObjHsBillboard_c_classInit_HS_STARv[0],
};
Lay1 data_ov031_0211192c = {{
    0x00c0012f,
    0x00000000,
    0x00000000,
    0x00010000,
    0x00000000,
    0x00000000,
}};
Lay2 g_profile_HS_Y_STAR = {
    &_Z38daObjHsBillboard_c_classInit_HS_Y_STARv[0],
    0x00c10130,
    0x00000000,
    0x00000000,
    0x00010000,
    0x00000000,
    0x00000000,
};
Lay3 g_profile_HS_B_STAR = {
    &_Z38daObjHsBillboard_c_classInit_HS_B_STARv[0],
    0x00c20131,
    0x00000000,
    0x00000000,
    0x00010000,
    0x00000000,
    0x00000000,
    0x00000000,
    &_ZTI18daObjHsBillboard_c[0],
};
