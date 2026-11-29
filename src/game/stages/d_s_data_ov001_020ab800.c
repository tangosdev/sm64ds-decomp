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
extern Lay0 _ZN3OAM13MM_MARIO_ICONE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZN3OAM19MM_MARIO_W_CAP_ICONE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZN3OAM19MM_MARIO_L_CAP_ICONE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZN3OAM20MM_MARIO_NO_CAP_ICONE;

Lay0 _ZN3OAM13MM_MARIO_ICONE = {{
    0x81f000f0,
    0xffffa180,
}};
Lay1 _ZN3OAM19MM_MARIO_W_CAP_ICONE = {{
    0x41f400f0,
    0x0000c149,
    0x000480f0,
    0x0000c14b,
    0x81f000f0,
    0xffffa180,
}};
Lay2 _ZN3OAM19MM_MARIO_L_CAP_ICONE = {{
    0x41f400f0,
    0x0000b109,
    0x000480f0,
    0x0000b10b,
    0x81f000f0,
    0xffffa180,
}};
Lay3 _ZN3OAM20MM_MARIO_NO_CAP_ICONE = {{
    0x41f400f0,
    0x0000a192,
    0x000480f0,
    0x0000a194,
    0x81f04000,
    0xffffa1c0,
}};
