#include "types.h"

typedef struct {
    void *f000;
    u32 f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_MG_FLOWER;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z23dScMgFlower_c_classInitv[];

Lay0 g_profile_MG_FLOWER = {
    &_Z23dScMgFlower_c_classInitv[0],
    0x01860186,
};
