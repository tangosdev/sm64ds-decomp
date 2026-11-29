#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    u32 f00c;
    void *f010;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI7dBgW_Kc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS7dBgW_Kc[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI4dBgW[];

Lay0 _ZTI7dBgW_Kc = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS7dBgW_Kc[0],
    &_ZTI4dBgW[0],
    0x00000000,
    &_ZTI7dBgW_Kc,
};
