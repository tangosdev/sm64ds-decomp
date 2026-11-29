#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS7daDkk_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov025_021137e4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTI7daDkk_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI11daDsnBase_c[];

Lay0 _ZTS7daDkk_c = {{
    0x44616437,
}};
Lay1 data_ov025_021137e4 = {{
    0x635f6b6b,
    0x00000000,
}};
Lay2 _ZTI7daDkk_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS7daDkk_c,
    &_ZTI11daDsnBase_c[0],
};
