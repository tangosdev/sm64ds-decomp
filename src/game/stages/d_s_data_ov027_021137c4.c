#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 w[5];
} Lay1;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI17daObjSlIceBlock_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS17daObjSlIceBlock_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_SL_ICEBLOCK;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z39daObjSlIceBlock_c_classInit_SL_ICEBLOCKv[];

Lay0 _ZTI17daObjSlIceBlock_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS17daObjSlIceBlock_c,
    &_ZTI10dBgActor_c[0],
};
Lay1 _ZTS17daObjSlIceBlock_c = {{
    0x61643731,
    0x536a624f,
    0x6563496c,
    0x636f6c42,
    0x00635f6b,
}};
Lay2 g_profile_SL_ICEBLOCK = {
    &_Z39daObjSlIceBlock_c_classInit_SL_ICEBLOCKv[0],
    0x0107005c,
    0x00000002,
    0x00060000,
    0x00500000,
};
