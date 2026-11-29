#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    void *f014;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI10dBgCh_Actr;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS10dBgCh_Actr;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI5dBgCh[];

Lay0 _ZTI10dBgCh_Actr = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS10dBgCh_Actr,
    &_ZTI5dBgCh[0],
};
Lay1 _ZTS10dBgCh_Actr = {
    0x42643031, 0x5f684367, 0x72746341, 0x00000000, 0x00000000, &_ZTI10dBgCh_Actr,
};
