#include "types.h"

#pragma define_section sec_data_blockTail ".data.blockTail"                                        \
                                          ".data.blockTail"                                        \
                                          ".data.blockTail" far_data
#pragma section sec_data_blockTail begin

typedef struct {
    void *f000;
    u32 f004;
} Lay0;
typedef struct {
    void *f000;
    u32 f004;
} Lay1;
typedef struct {
    void *f000;
    u32 f004;
} Lay2;
typedef struct {
    u32 w[3];
} Lay3;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay4;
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
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov098_0213c71c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov098_0213c724;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov098_0213c72c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZTS7daWbm_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 _ZTI7daWbm_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 g_profile_WATERBOMB;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7daWbm_c11StateBounceEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7daWbm_c9StateDropEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7daWbm_c9StateFallEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI12dEnemyBase_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z17daWbm_c_classInitv[];

Lay0 data_ov098_0213c71c = {
    &_ZN7daWbm_c11StateBounceEv[0],
    0x00000000,
};
Lay1 data_ov098_0213c724 = {
    &_ZN7daWbm_c9StateDropEv[0],
    0x00000000,
};
Lay2 data_ov098_0213c72c = {
    &_ZN7daWbm_c9StateFallEv[0],
    0x00000000,
};
Lay3 _ZTS7daWbm_c = {{
    0x57616437,
    0x635f6d62,
    0x00000000,
}};
Lay4 _ZTI7daWbm_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS7daWbm_c,
    &_ZTI12dEnemyBase_c[0],
};
Lay5 g_profile_WATERBOMB = {
    &_Z17daWbm_c_classInitv[0],
    0x003000d0,
    0x00000002,
    0x00064000,
    0x00064000,
    0x01000000,
    0x00640000,
    0x00000000,
    &_ZTI7daWbm_c,
};

#pragma section sec_data_blockTail end
