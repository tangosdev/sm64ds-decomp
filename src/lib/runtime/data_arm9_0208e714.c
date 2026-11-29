#include "types.h"

typedef struct {
    void *f000;
    void *f004;
} Lay0;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    void *f010;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI8dClipper;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS8dClipper;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi17__class_type_infoE[1];

Lay0 _ZTI8dClipper = {
    &_ZTVN3abi17__class_type_infoE[0],
    &_ZTS8dClipper,
};
Lay1 _ZTS8dClipper = {
    0x6c436438, 0x65707069, 0x00000072, 0x00000000, &_ZTI8dClipper,
};
