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
extern Lay0 _ZN3OAM13MM_YOSHI_ICONE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZN3OAM19MM_YOSHI_L_CAP_ICONE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZN3OAM19MM_YOSHI_M_CAP_ICONE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZN3OAM19MM_YOSHI_W_CAP_ICONE;

Lay0 _ZN3OAM13MM_YOSHI_ICONE = {{
    0x81f000f0,
    0xffffd18c,
}};
Lay1 _ZN3OAM19MM_YOSHI_L_CAP_ICONE = {{
    0x41f400eb,
    0x0000b103,
    0x000480eb,
    0x0000b105,
    0x81f000f0,
    0xffffd18c,
}};
Lay2 _ZN3OAM19MM_YOSHI_M_CAP_ICONE = {{
    0x41f400ea,
    0x0000a100,
    0x000480ea,
    0x0000a102,
    0x81f000f0,
    0xffffd18c,
}};
Lay3 _ZN3OAM19MM_YOSHI_W_CAP_ICONE = {{
    0x41f400ea,
    0x0000c106,
    0x000480ea,
    0x0000c108,
    0x81f000f0,
    0xffffd18c,
}};
