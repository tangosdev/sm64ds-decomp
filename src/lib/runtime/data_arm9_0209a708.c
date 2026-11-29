#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTIN3abi21__vmi_class_type_infoE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTSN3abi21__vmi_class_type_infoE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTIN3abi17__class_type_infoE[];

Lay0 _ZTIN3abi21__vmi_class_type_infoE = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTSN3abi21__vmi_class_type_infoE[0],
    &_ZTIN3abi17__class_type_infoE[0],
};
