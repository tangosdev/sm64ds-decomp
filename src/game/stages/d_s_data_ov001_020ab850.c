#include "types.h"

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[6];
} Lay1;
typedef struct {
    u32 w[6];
} Lay2;
typedef struct {
    u32 w[6];
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM13MM_LUIGI_ICONE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZN3OAM19MM_LUIGI_W_CAP_ICONE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZN3OAM19MM_LUIGI_M_CAP_ICONE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZN3OAM20MM_LUIGI_NO_CAP_ICONE;

Lay0 _ZN3OAM13MM_LUIGI_ICONE = {{
    0x81f000f0,
    0xffffb184,
}};
Lay1 _ZN3OAM19MM_LUIGI_W_CAP_ICONE = {{
    0x41f400f0,
    0x0000c14c,
    0x000480f0,
    0x0000c14e,
    0x81f000f0,
    0xffffb184,
}};
Lay2 _ZN3OAM19MM_LUIGI_M_CAP_ICONE = {{
    0x41f400f0,
    0x0000a10c,
    0x000480f0,
    0x0000a10e,
    0x81f000f0,
    0xffffb184,
}};
Lay3 _ZN3OAM20MM_LUIGI_NO_CAP_ICONE = {{
    0x81f04000,
    0x0000b1c4,
    0x41f400f0,
    0x0000b195,
    0x000480f0,
    0xffffb197,
}};
