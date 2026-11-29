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
extern Lay0 _ZTS7daOts_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov027_021138a8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTI12daIDonketu_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS12daIDonketu_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI7daOts_c[];

Lay0 _ZTS7daOts_c = {{
    0x4f616437,
}};
Lay1 data_ov027_021138a8 = {{
    0x635f7374,
    0x00000000,
}};
Lay2 _ZTI12daIDonketu_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS12daIDonketu_c[0],
    &_ZTI7daOts_c[0],
};
