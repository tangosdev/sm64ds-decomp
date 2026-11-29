#include "types.h"

typedef struct {
    void *f000;
    u32 f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov064_0211bf88;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN16daObjFl_Puzzle_c13StateMoveNegZEv[];

Lay0 data_ov064_0211bf88 = {
    &_ZN16daObjFl_Puzzle_c13StateMoveNegZEv[0],
    0x00000000,
};
