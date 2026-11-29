#include "types.h"

typedef struct {
    void *f000;
    void *f004;
} Lay0;
typedef struct {
    u32 w[3];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI8dM3dGSph;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS8dM3dGSph;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi17__class_type_infoE[1];

Lay0 _ZTI8dM3dGSph = {
    &_ZTVN3abi17__class_type_infoE[0],
    &_ZTS8dM3dGSph,
};
Lay1 _ZTS8dM3dGSph = {{
    0x334d6438,
    0x70534764,
    0x00000068,
}};
