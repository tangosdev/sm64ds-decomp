#include "types.h"

#pragma define_section sec_data_gap50 ".data.gap50"                                                \
                                      ".data.gap50"                                                \
                                      ".data.gap50" far_data
#pragma section sec_data_gap50 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay2;
typedef struct {
    u32 w[5];
} Lay3;
typedef struct {
    u32 w[6];
} Lay4;
typedef struct {
    u32 w[6];
} Lay5;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    void *f020;
} Lay6;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI17dMgTrmpln2Mario_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTI18dMgTrmpln3DMario_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTI23dMgTrmpRingObjAdapter_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZTS17dMgTrmpln2Mario_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 _ZTS18dMgTrmpln3DMario_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 _ZTS19dMgTrmpObjAdapter_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 _ZTS23dMgTrmpRingObjAdapter_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI19dMgTrmpObjAdapter_c[];

Lay0 _ZTI17dMgTrmpln2Mario_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS17dMgTrmpln2Mario_c,
    &_ZTI23dMgTrmpRingObjAdapter_c,
};
Lay1 _ZTI18dMgTrmpln3DMario_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS18dMgTrmpln3DMario_c,
    &_ZTI19dMgTrmpObjAdapter_c[0],
};
Lay2 _ZTI23dMgTrmpRingObjAdapter_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS23dMgTrmpRingObjAdapter_c,
    &_ZTI19dMgTrmpObjAdapter_c[0],
};
Lay3 _ZTS17dMgTrmpln2Mario_c = {{
    0x4d643731,
    0x6d725467,
    0x326e6c70,
    0x6972614d,
    0x00635f6f,
}};
Lay4 _ZTS18dMgTrmpln3DMario_c = {{
    0x4d643831,
    0x6d725467,
    0x336e6c70,
    0x72614d44,
    0x635f6f69,
    0x00000000,
}};
Lay5 _ZTS19dMgTrmpObjAdapter_c = {{
    0x4d643931,
    0x6d725467,
    0x6a624f70,
    0x70616441,
    0x5f726574,
    0x00000063,
}};
Lay6 _ZTS23dMgTrmpRingObjAdapter_c = {
    0x4d643332, 0x6d725467, 0x6e695270,
    0x6a624f67, 0x70616441, 0x5f726574,
    0x00000063, 0x00000000, &_ZTI18dMgTrmpln3DMario_c,
};

#pragma section sec_data_gap50 end
