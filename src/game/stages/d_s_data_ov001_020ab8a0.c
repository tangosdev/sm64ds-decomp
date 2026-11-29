#include "types.h"

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[4];
} Lay1;
typedef struct {
    u32 w[6];
} Lay2;
typedef struct {
    u32 w[6];
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM13MM_WARIO_ICONE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZN3OAM20MM_WARIO_NO_CAP_ICONE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZN3OAM19MM_WARIO_L_CAP_ICONE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZN3OAM19MM_WARIO_M_CAP_ICONE;

Lay0 _ZN3OAM13MM_WARIO_ICONE = {{
    0x81f000f0,
    0xffffc188,
}};
Lay1 _ZN3OAM20MM_WARIO_NO_CAP_ICONE = {{
    0x81f04000,
    0x0000c1c8,
    0x81f040f0,
    0xffffc198,
}};
Lay2 _ZN3OAM19MM_WARIO_L_CAP_ICONE = {{
    0x41f400f0,
    0x0000b14f,
    0x000480f0,
    0x0000b151,
    0x81f000f0,
    0xffffc188,
}};
Lay3 _ZN3OAM19MM_WARIO_M_CAP_ICONE = {{
    0x41f400f0,
    0x0000a10f,
    0x000480f0,
    0x0000a111,
    0x81f000f0,
    0xffffc188,
}};
