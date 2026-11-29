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
extern Lay0 g_profile_HS_UPDOWN_LIFT;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z48daObjRotateUpdownLift_c_classInit_HS_UPDOWN_LIFTv[];

Lay0 g_profile_HS_UPDOWN_LIFT = {
    &_Z48daObjRotateUpdownLift_c_classInit_HS_UPDOWN_LIFTv[0],
    0x012a001e,
    0x00000002,
    0x00000000,
    0x00500000,
    0x01000000,
    0x00000000,
};
