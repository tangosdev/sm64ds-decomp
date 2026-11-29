#include "types.h"

typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_BLOCK_S;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z23daObjBlockS_c_classInitv[];

Lay0 g_profile_BLOCK_S = {
    &_Z23daObjBlockS_c_classInitv[0],
    0x002500c2,
    0x00000082,
    0x00032000,
    0x00064000,
    0x01000000,
    0x01000000,
};
