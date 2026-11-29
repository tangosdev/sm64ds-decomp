#include "types.h"

typedef struct {
    void *f000;
    u32 f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov024_021138bc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c25OnAimedAtWithEggReturnVecEv[];

Lay0 data_ov024_021138bc = {
    &_ZN8dActor_c25OnAimedAtWithEggReturnVecEv[0],
    0x00000000,
};
