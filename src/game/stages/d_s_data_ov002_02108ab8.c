#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
    void *f018;
    u32 f01c;
    void *f020;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov002_02108ab8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov002_0210d794[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov002_0210dce0[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov002_0210dcc8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov002_0210d8f4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov002_0210dcd0[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov002_0210dcd8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov009_021135f4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI13daObjBlockL_c[];

Lay0 data_ov002_02108ab8 = {
    &data_ov002_0210d794[0], &data_ov002_0210dce0[0],
    &data_ov002_0210dcc8[0], &data_ov002_0210d8f4[0],
    &data_ov002_0210dcd0[0], &data_ov002_0210dcd8[0],
    &data_ov009_021135f4[0], 0x00000000,
    &_ZTI13daObjBlockL_c[0],
};
