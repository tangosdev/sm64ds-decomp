#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    u32 f008;
    void *f00c;
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay2;
typedef struct {
    u32 w[6];
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_0208ee00;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTIN8dGraph_c10callback_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTVN8dGraph_c10callback_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZTSN8dGraph_c10callback_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi17__class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dGraph_c10callback_c14GraphCallback0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dGraph_c10callback_c14GraphCallback1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dGraph_c10callback_c14GraphCallback2Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dGraph_c10callback_c14GraphCallback3Ev[];

Lay0 data_0208ee00 = {{
    0x00000001,
}};
Lay1 _ZTIN8dGraph_c10callback_cE = {
    &_ZTVN3abi17__class_type_infoE[0],
    &_ZTSN8dGraph_c10callback_cE,
    0x00000000,
    &_ZTIN8dGraph_c10callback_cE,
};
Lay2 _ZTVN8dGraph_c10callback_cE = {
    &_ZN8dGraph_c10callback_c14GraphCallback0Ev[0],
    &_ZN8dGraph_c10callback_c14GraphCallback1Ev[0],
    &_ZN8dGraph_c10callback_c14GraphCallback2Ev[0],
    &_ZN8dGraph_c10callback_c14GraphCallback3Ev[0],
};
Lay3 _ZTSN8dGraph_c10callback_cE = {{
    0x4764384e,
    0x68706172,
    0x3031635f,
    0x6c6c6163,
    0x6b636162,
    0x0045635f,
}};
