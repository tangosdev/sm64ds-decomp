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
extern Lay0 g_profile_UPDOWN_LIFT;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z45daObjRotateUpdownLift_c_classInit_UPDOWN_LIFTv[];

Lay0 g_profile_UPDOWN_LIFT = {
    &_Z45daObjRotateUpdownLift_c_classInit_UPDOWN_LIFTv[0],
    0x0129001d,
    0x01000002,
    0x00000000,
    0x00200000,
    0x01000000,
    0x01000000,
};
