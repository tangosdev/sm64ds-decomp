#include "types.h"

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;
typedef struct {
    u32 w[3];
} Lay2;
typedef struct {
    u32 w[3];
} Lay3;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay4;
typedef struct {
    u32 w[8];
} Lay5;
typedef struct {
    u32 w[8];
} Lay6;
typedef struct {
    u32 w[8];
} Lay7;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_02092810;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_02092808;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_02092818;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_02092824;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_02092830;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_0209283c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_0209285c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_0209287c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7Message13func_0203128cEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7Message11AddChoiceVSEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7Message13AddCharPairVSEv[];

Lay0 data_02092810 = {{
    0xf8f6f4f2,
    0x00fefcfa,
}};
Lay1 data_02092808 = {{
    0x000a0064,
    0x00000001,
}};
Lay2 data_02092818 = {{
    0xffffffff,
    0xffffffff,
    0x0000ffff,
}};
Lay3 data_02092824 = {{
    0x03020100,
    0x07060504,
    0x00000908,
}};
Lay4 data_02092830 = {
    &_ZN7Message13func_0203128cEv[0],
    &_ZN7Message11AddChoiceVSEv[0],
    &_ZN7Message13AddCharPairVSEv[0],
};
Lay5 data_0209283c = {{
    0x00000000,
    0x0000000f,
    0x000000ff,
    0x00000fff,
    0x0000ffff,
    0x000fffff,
    0x00ffffff,
    0x0fffffff,
}};
Lay6 data_0209285c = {{
    0xffffffff,
    0xdddddddd,
    0xbbbbbbbb,
    0x99999999,
    0x77777777,
    0x55555555,
    0x33333333,
    0x11111111,
}};
Lay7 data_0209287c = {{
    0xffffffff,
    0xfffffff0,
    0xffffff00,
    0xfffff000,
    0xffff0000,
    0xfff00000,
    0xff000000,
    0xf0000000,
}};
