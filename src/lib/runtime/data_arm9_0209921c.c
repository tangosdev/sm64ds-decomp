#include "types.h"

typedef struct {
    void *f000;
    void *f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI5dBgPc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi17__class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS5dBgPc[];

Lay0 _ZTI5dBgPc = {
    &_ZTVN3abi17__class_type_infoE[0],
    &_ZTS5dBgPc[0],
};
