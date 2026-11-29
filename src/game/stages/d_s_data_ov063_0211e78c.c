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
extern Lay0 g_profile_BOSS_TERESA;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z29daTrs_c_classInit_BOSS_TERESAv[];

Lay0 g_profile_BOSS_TERESA = {
    &_Z29daTrs_c_classInit_BOSS_TERESAv[0],
    0x003200d2,
    0x00000006,
    0x000c8000,
    0x000c8000,
    0x01000000,
    0x00a00000,
};
