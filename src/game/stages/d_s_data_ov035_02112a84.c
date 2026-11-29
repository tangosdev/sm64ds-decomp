#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 w[5];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI16daObjCtMecha10_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS16daObjCtMecha10_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];

Lay0 _ZTI16daObjCtMecha10_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS16daObjCtMecha10_c,
    &_ZTI10dBgActor_c[0],
};
Lay1 _ZTS16daObjCtMecha10_c = {{
    0x61643631,
    0x436a624f,
    0x63654d74,
    0x30316168,
    0x0000635f,
}};
