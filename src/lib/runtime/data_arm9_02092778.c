#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[1];
} Lay1;
typedef struct {
    u32 w[2];
} Lay2;
typedef struct {
    u32 w[2];
} Lay3;
typedef struct {
    u32 w[2];
} Lay4;
typedef struct {
    u32 w[2];
} Lay5;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay6;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay7;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay8;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay9;
typedef struct {
    u32 f000;
    void *f004;
    u32 f008;
    void *f00c;
    void *f010;
    void *f014;
    u32 f018;
} Lay10;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_0209277c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_02092778;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_02092780;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_02092788;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_02092798;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_02092790;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_020927a0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_020927c4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 data_020927b0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 data_020927d8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay10 data_020927ec;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_02096394[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_020965e0[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_02096808[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_02096a7c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_02096cb4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_020945f0[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_02094be4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_020951c4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_020957f8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_02095dfc[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_02097fd4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_02098214[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_0209843c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_020986e0[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_02098918[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 func_02030dac[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 func_02030ca0[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 func_02030c38[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 func_02030b58[];

Lay0 data_0209277c = {{
    0x00000001,
}};
Lay1 data_02092778 = {{
    0x00000001,
}};
Lay2 data_02092780 = {{
    0x41f800f8,
    0xffff509c,
}};
Lay3 data_02092788 = {{
    0x41f800f8,
    0xffff5094,
}};
Lay4 data_02092798 = {{
    0x41f800f8,
    0xffff5098,
}};
Lay5 data_02092790 = {{
    0x41f800f8,
    0xffff5096,
}};
Lay6 data_020927a0 = {
    &data_02092788,
    &data_02092790,
    &data_02092798,
    &data_02092780,
};
Lay7 data_020927c4 = {
    &data_02096394[0], &data_020965e0[0], &data_02096808[0], &data_02096a7c[0], &data_02096cb4[0],
};
Lay8 data_020927b0 = {
    &data_020945f0[0], &data_02094be4[0], &data_020951c4[0], &data_020957f8[0], &data_02095dfc[0],
};
Lay9 data_020927d8 = {
    &data_02097fd4[0], &data_02098214[0], &data_0209843c[0], &data_020986e0[0], &data_02098918[0],
};
Lay10 data_020927ec = {
    0x00000000,        &func_02030dac[0], 0x00000000, &func_02030ca0[0],
    &func_02030c38[0], &func_02030b58[0], 0x00000000,
};
