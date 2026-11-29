#include "types.h"

typedef struct {
    void *f000;
    void *f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTISt9type_info;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi17__class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTSSt9type_info[];

Lay0 _ZTISt9type_info = {
    &_ZTVN3abi17__class_type_infoE[0],
    &_ZTSSt9type_info[0],
};
