#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov095_021375a4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov063_0211ec38[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov009_02113aa0[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov010_02112aa8[];

Lay0 data_ov095_021375a4 = {
    &data_ov063_0211ec38[0],
    &data_ov009_02113aa0[0],
    &data_ov010_02112aa8[0],
};
