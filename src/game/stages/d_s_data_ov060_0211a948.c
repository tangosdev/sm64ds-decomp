#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 w[4];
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

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI10daKpa3Bg_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS10daKpa3Bg_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_KOOPA3BG;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z20daKpa3Bg_c_classInitv[];

Lay0 _ZTI10daKpa3Bg_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS10daKpa3Bg_c,
    &_ZTI10dBgActor_c[0],
};
Lay1 _ZTS10daKpa3Bg_c = {{
    0x61643031,
    0x3361704b,
    0x635f6742,
    0x00000000,
}};
Lay2 g_profile_KOOPA3BG = {
    &_Z20daKpa3Bg_c_classInitv[0],
    0x009200a7,
    0x00000000,
    0x00190000,
    0x00190000,
    0x01000000,
    0x01900000,
};
