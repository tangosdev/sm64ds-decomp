#include "types.h"

typedef struct {
    u32 w[3];
} Lay0;
typedef struct {
    u32 w[3];
} Lay1;
typedef struct {
    u32 w[3];
} Lay2;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211c660;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov075_0211c654;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTS9dEntObj_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZTI9dEntObj_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI7dBase_c[];

Lay0 data_ov075_0211c660 = {{
    0x00000000,
    0x00001000,
    0x00000000,
}};
Lay1 data_ov075_0211c654 = {{
    0x00000000,
    0x0015e000,
    0xffce0000,
}};
Lay2 _ZTS9dEntObj_c = {{
    0x6e456439,
    0x6a624f74,
    0x0000635f,
}};
Lay3 _ZTI9dEntObj_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS9dEntObj_c,
    &_ZTI7dBase_c[0],
};
