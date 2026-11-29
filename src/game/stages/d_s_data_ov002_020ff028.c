#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    u32 f00c;
    u32 f010;
    u32 f014;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay0 data_ov002_020ff028;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov002_0210da40[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov002_0210d9a0[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov002_0210d9c0[];

const Lay0 data_ov002_020ff028 = {
    &data_ov002_0210da40[0],
    &data_ov002_0210d9a0[0],
    &data_ov002_0210d9c0[0],
    0x00000000,
    0x00000000,
    0x00000000,
};
