#include "types.h"

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    void *f000;
    u32 f004;
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay2;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay3;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay4;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    void *f014;
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 gPlayerHealth;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 g_profile_STAGE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTI10dScStage_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_0209214c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 _ZTIN10dScStage_c15graphCallback_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 _ZTS10dScStage_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z20dScStage_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI8dScene_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_02075650[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_02075670[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_02075690[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTSN10dScStage_c15graphCallback_cE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTIN8dGraph_c10callback_cE[];

Lay0 gPlayerHealth = {{
    0x08800880,
    0x08800880,
}};
Lay1 g_profile_STAGE = {
    &_Z20dScStage_c_classInitv[0],
    0x00060003,
};
Lay2 _ZTI10dScStage_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS10dScStage_c,
    &_ZTI8dScene_c[0],
};
Lay3 data_0209214c = {
    &data_02075650[0],
    &data_02075670[0],
    &data_02075690[0],
};
Lay4 _ZTIN10dScStage_c15graphCallback_cE = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTSN10dScStage_c15graphCallback_cE[0],
    &_ZTIN8dGraph_c10callback_cE[0],
};
Lay5 _ZTS10dScStage_c = {
    0x53643031, 0x61745363, 0x635f6567,
    0x00000000, 0x00000000, &_ZTIN10dScStage_c15graphCallback_cE,
};
