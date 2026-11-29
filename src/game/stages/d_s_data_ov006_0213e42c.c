#include "types.h"

typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    void *f018;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSingle3DCommonNcgByLanguage;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI19dScMgSingle3DBase_c[];

Lay0 sSingle3DCommonNcgByLanguage = {
    0x000000c2,
    0x000000c4,
    0x000000bf,
    0x000000c0,
    0x000000c1,
    0x00000000,
    &_ZTI19dScMgSingle3DBase_c[0],
};
