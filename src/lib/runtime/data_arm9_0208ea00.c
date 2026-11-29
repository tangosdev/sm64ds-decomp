#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI10dFdColor_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS10dFdColor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI15dFdBrightness_c[];

Lay0 _ZTI10dFdColor_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS10dFdColor_c[0],
    &_ZTI15dFdBrightness_c[0],
};
