#include "types.h"

typedef struct {
    void *f000;
    u32 f004;
} Lay0;
typedef struct {
    u32 w[3];
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay2;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    u32 f00c;
    void *f010;
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_MULTIBOOT;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS7dScMB_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTI7dScMB_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZTIN7dScMB_c15graphCallback_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z17dScMB_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI8dScene_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTSN7dScMB_c15graphCallback_cE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTIN8dGraph_c10callback_cE[];

Lay0 g_profile_MULTIBOOT = {
    &_Z17dScMB_c_classInitv[0],
    0x01680168,
};
Lay1 _ZTS7dScMB_c = {{
    0x63536437,
    0x635f424d,
    0x00000000,
}};
Lay2 _ZTI7dScMB_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS7dScMB_c,
    &_ZTI8dScene_c[0],
};
Lay3 _ZTIN7dScMB_c15graphCallback_cE = {
    &_ZTVN3abi20__si_class_type_infoE[0], &_ZTSN7dScMB_c15graphCallback_cE[0],
    &_ZTIN8dGraph_c10callback_cE[0],      0x00000000,
    &_ZTIN7dScMB_c15graphCallback_cE,
};
