#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI12dScMgSlot1_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS12dScMgSlot1_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI11dScMgBase_c[];

Lay0 _ZTI12dScMgSlot1_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS12dScMgSlot1_c[0],
    &_ZTI11dScMgBase_c[0],
};
