#include "types.h"

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;
typedef struct {
    u32 w[4];
} Lay2;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay3;
typedef struct {
    u32 w[8];
} Lay4;
typedef struct {
    u32 w[8];
} Lay5;
typedef struct {
    u32 w[8];
} Lay6;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov001_020ab938;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov001_020ab940;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov001_020ab958;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZN3OAM10LIFE_ICONSE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov001_020ab968;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov001_020ab988;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov001_020ab9a8;

Lay0 data_ov001_020ab938 = {{
    0x41f800f8,
    0xffff6000,
}};
Lay1 data_ov001_020ab940 = {{
    0x41f800f8,
    0xffff6002,
}};
Lay2 data_ov001_020ab958 = {{
    0x41f000f8,
    0x0000d072,
    0x000080f8,
    0xffffd074,
}};
Lay3 _ZN3OAM10LIFE_ICONSE = {
    &data_ov001_020ab988,
    &data_ov001_020ab9a8,
    &data_ov001_020ab968,
    &data_ov001_020ab958,
};
Lay4 data_ov001_020ab968 = {{
    0x41f000f4,
    0x0000c06f,
    0x000080f4,
    0x0000c071,
    0x01f04004,
    0x0000c0af,
    0x00000004,
    0xffffc0b1,
}};
Lay5 data_ov001_020ab988 = {{
    0x41f000f4,
    0x0000a069,
    0x000080f4,
    0x0000a06b,
    0x01f04004,
    0x0000a0a9,
    0x00000004,
    0xffffa0ab,
}};
Lay6 data_ov001_020ab9a8 = {{
    0x41f000f4,
    0x0000b06c,
    0x000080f4,
    0x0000b06e,
    0x01f04004,
    0x0000b0ac,
    0x00000004,
    0xffffb0ae,
}};
