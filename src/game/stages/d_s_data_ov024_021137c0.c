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

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI16daObjDlPyramid_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTI21daObjDlPyramidDummy_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTS16daObjDlPyramid_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS21daObjDlPyramidDummy_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI8dActor_c[];

Lay0 _ZTI16daObjDlPyramid_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS16daObjDlPyramid_c,
    &_ZTI10dBgActor_c[0],
};
Lay1 _ZTI21daObjDlPyramidDummy_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS21daObjDlPyramidDummy_c[0],
    &_ZTI8dActor_c[0],
};
Lay2 _ZTS16daObjDlPyramid_c = {{
    0x61643631,
    0x446a624f,
    0x7279506c,
}};
