#include "types.h"

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;
typedef struct {
    u32 w[2];
} Lay2;
typedef struct {
    u32 w[6];
} Lay3;
typedef struct {
    u32 w[6];
} Lay4;
typedef struct {
    u32 w[6];
} Lay5;
typedef struct {
    u32 w[8];
} Lay6;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
    void *f018;
    void *f01c;
    void *f020;
} Lay7;
typedef struct {
    u32 w[16];
} Lay8;
typedef struct {
    u32 w[24];
} Lay9;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov001_020abc44;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov001_020abc34;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov001_020abc3c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov001_020abc7c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov001_020abc4c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov001_020abc64;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov001_020abc94;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_ov001_020abcb4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 data_ov001_020abcd8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 data_ov001_020abd18;

Lay0 data_ov001_020abc44 = {{
    0x41f800f0,
    0xffffa01a,
}};
Lay1 data_ov001_020abc34 = {{
    0x41f800f0,
    0xffffb01c,
}};
Lay2 data_ov001_020abc3c = {{
    0x41f800f0,
    0xffffc01e,
}};
Lay3 data_ov001_020abc7c = {{
    0x81e800e8,
    0x00009014,
    0x800880e8,
    0x00009018,
    0x41f80008,
    0xffff9096,
}};
Lay4 data_ov001_020abc4c = {{
    0x81e800e8,
    0x00009008,
    0x800880e8,
    0x0000900c,
    0x41f80008,
    0xffff908a,
}};
Lay5 data_ov001_020abc64 = {{
    0x81e800e8,
    0x0000900e,
    0x800880e8,
    0x00009012,
    0x41f80008,
    0xffff9090,
}};
Lay6 data_ov001_020abc94 = {{
    0x41f800c0,
    0x0000a01a,
    0x81e800b8,
    0x00009008,
    0x800880b8,
    0x0000900c,
    0x41f800d8,
    0xffff908a,
}};
Lay7 data_ov001_020abcb4 = {
    &data_ov001_020abc4c, &data_ov001_020abc64, &data_ov001_020abc7c,
    &data_ov001_020abc44, &data_ov001_020abc34, &data_ov001_020abc3c,
    &data_ov001_020abc94, &data_ov001_020abcd8, &data_ov001_020abd18,
};
Lay8 data_ov001_020abcd8 = {{
    0x41d800c0,
    0x0000b01c,
    0x81c800b8,
    0x0000900e,
    0x81e880b8,
    0x00009012,
    0x41d800d8,
    0x00009090,
    0x401800c0,
    0x0000c01e,
    0x800800b8,
    0x00009014,
    0x802880b8,
    0x00009018,
    0x401800d8,
    0xffff9096,
}};
Lay9 data_ov001_020abd18 = {{
    0x41f800c0, 0x0000a01a, 0x81e800b8, 0x00009008, 0x800880b8, 0x0000900c, 0x41f800d8, 0x0000908a,
    0x41b000d8, 0x0000b01c, 0x81a000d0, 0x0000900e, 0x81c080d0, 0x00009012, 0x41b000f0, 0x00009090,
    0x404000d8, 0x0000c01e, 0x803000d0, 0x00009014, 0x805080d0, 0x00009018, 0x404000f0, 0xffff9096,
}};
