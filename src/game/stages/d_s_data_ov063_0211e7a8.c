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
extern Lay0 g_profile_T_BASKET;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z21daTBasket_c_classInitv[];

Lay0 g_profile_T_BASKET = {
    &_Z21daTBasket_c_classInitv[0],
    0x003400d4,
    0x00000002,
    0x00064000,
    0x00064000,
    0x01000000,
    0x00a00000,
};
