#include "types.h"

typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_KM3_DORIFU;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z27daObjKm3_Dorifu_c_classInitv[];

Lay0 g_profile_KM3_DORIFU = {
    &_Z27daObjKm3_Dorifu_c_classInitv[0],
    0x00e00099,
    0x00000000,
};
