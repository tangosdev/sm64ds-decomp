#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 w[4];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI11daTrsTrap_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS11daTrsTrap_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI8dActor_c[];

Lay0 _ZTI11daTrsTrap_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS11daTrsTrap_c,
    &_ZTI8dActor_c[0],
};
Lay1 _ZTS11daTrsTrap_c = {{
    0x61643131,
    0x54737254,
    0x5f706172,
    0x00000063,
}};
