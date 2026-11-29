#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay1;
typedef struct {
    u32 w[3];
} Lay2;
typedef struct {
    u32 w[4];
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI12daDossyCap_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTI9daDossy_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTS9daDossy_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZTS12daDossyCap_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI8dActor_c[];

Lay0 _ZTI12daDossyCap_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS12daDossyCap_c,
    &_ZTI8dActor_c[0],
};
Lay1 _ZTI9daDossy_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS9daDossy_c,
    &_ZTI8dActor_c[0],
};
Lay2 _ZTS9daDossy_c = {{
    0x44616439,
    0x7973736f,
    0x0000635f,
}};
Lay3 _ZTS12daDossyCap_c = {{
    0x61643231,
    0x73736f44,
    0x70614379,
    0x0000635f,
}};
