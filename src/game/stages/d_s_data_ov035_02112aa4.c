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
extern Lay0 g_profile_CT_MECHA10;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov035_02112aa8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_CT_MECHA12L;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 g_profile_CT_MECHA12S;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z37daObjCtMecha10_c_classInit_CT_MECHA10v[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z38daObjCtMecha10_c_classInit_CT_MECHA12Lv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z38daObjCtMecha10_c_classInit_CT_MECHA12Sv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI16daObjCtMecha10_c[];

Lay0 g_profile_CT_MECHA10 = {
    &_Z37daObjCtMecha10_c_classInit_CT_MECHA10v[0],
};
Lay1 data_ov035_02112aa8 = {{
    0x00f20077,
    0x00000002,
    0x00060000,
    0x01000000,
    0x01000000,
    0x00000000,
}};
Lay2 g_profile_CT_MECHA12L = {
    &_Z38daObjCtMecha10_c_classInit_CT_MECHA12Lv[0],
    0x00f40079,
    0x00000003,
    0x00060000,
    0x00250000,
    0x01000000,
    0x00000000,
};
Lay3 g_profile_CT_MECHA12S = {
    &_Z38daObjCtMecha10_c_classInit_CT_MECHA12Sv[0],
    0x00f5007a,
    0x00000003,
    0x00060000,
    0x00250000,
    0x01000000,
    0x00000000,
    0x00000000,
    &_ZTI16daObjCtMecha10_c[0],
};
