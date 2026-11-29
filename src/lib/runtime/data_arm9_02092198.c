#include "types.h"

typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    u32 f020;
    void *f024;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTSN10dScStage_c15graphCallback_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dScStage_c[];

Lay0 _ZTSN10dScStage_c15graphCallback_cE = {
    0x6430314e, 0x74536353, 0x5f656761, 0x67353163, 0x68706172,
    0x6c6c6143, 0x6b636162, 0x0045635f, 0x00000000, &_ZTI10dScStage_c[0],
};
