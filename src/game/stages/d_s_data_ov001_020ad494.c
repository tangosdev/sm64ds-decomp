#include "types.h"

typedef struct {
    void *f000;
    void *f004;
} Lay0;
typedef struct {
    u32 w[3];
} Lay1;
typedef struct {
    u32 w[3];
} Lay2;
typedef struct {
    u32 w[4];
} Lay3;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    u32 f020;
    u32 f024;
    u32 f028;
    u32 f02c;
} Lay4;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    u32 f020;
    u32 f024;
    u32 f028;
    u32 f02c;
} Lay5;
typedef struct {
    u32 f000;
    u32 f004;
    void *f008;
    u32 f00c;
    void *f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    u32 f020;
    u32 f024;
    void *f028;
    void *f02c;
    u32 f030;
    u32 f034;
    u32 f038;
} Lay6;
typedef struct {
    u32 f000;
    u32 f004;
    void *f008;
    u32 f00c;
    void *f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    u32 f020;
    u32 f024;
    void *f028;
    void *f02c;
    u32 f030;
    u32 f034;
    u32 f038;
} Lay7;
typedef struct {
    u32 f000;
    void *f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    u32 f020;
    u32 f024;
    u32 f028;
    u32 f02c;
    u32 f030;
    void *f034;
    void *f038;
    u32 f03c;
} Lay8;
typedef struct {
    u32 f000;
    void *f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    u32 f020;
    u32 f024;
    u32 f028;
    u32 f02c;
    u32 f030;
    void *f034;
    void *f038;
    u32 f03c;
    u32 f040;
} Lay9;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV9dThIcon_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov001_020ad49c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov001_020ad4a8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov001_020ad4b4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov001_020ad4c4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov001_020ad4f4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov001_020ad560;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_ov001_020ad524;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 data_ov001_020ad59c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 data_ov001_020ad5dc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN9dThIcon_c8BehaviorEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN9dThIcon_c6RenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov001_020ab610[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov001_020ad640[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov001_020ab618[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov001_020ad644[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov001_020ab5fc[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov001_020ab5f8[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov001_020ab608[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov001_020ab60c[];

Lay0 _ZTV9dThIcon_c = {
    &_ZN9dThIcon_c8BehaviorEv[0],
    &_ZN9dThIcon_c6RenderEv[0],
};
Lay1 data_ov001_020ad49c = {{
    0x5f74616d,
    0x64616873,
    0x0000776f,
}};
Lay2 data_ov001_020ad4a8 = {{
    0x64616873,
    0x635f776f,
    0x00656275,
}};
Lay3 data_ov001_020ad4b4 = {{
    0x64616873,
    0x635f776f,
    0x6e696c79,
    0x00726564,
}};
Lay4 data_ov001_020ad4c4 = {
    &data_ov001_020ad49c, 0xffffffff, 0xffffffff, 0x00001000, 0x00001000, 0x00000000,
    0x00000000,           0x00000000, 0x00000000, 0x001f0080, 0x00008000, 0x00000000,
};
Lay5 data_ov001_020ad4f4 = {
    &data_ov001_020ad49c, 0xffffffff, 0xffffffff, 0x00001000, 0x00001000, 0x00000000,
    0x00000000,           0x00000000, 0x00000000, 0x001f0080, 0x00008000, 0x00000000,
};
Lay6 data_ov001_020ad560 = {
    0x00000000,
    0x00000001,
    &data_ov001_020ad5dc,
    0x00000001,
    &data_ov001_020ab610[0],
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000001,
    &data_ov001_020ad4c4,
    &data_ov001_020ad640[0],
    0x00000000,
    0x00000000,
    0x00000000,
};
Lay7 data_ov001_020ad524 = {
    0x00000000,
    0x00000001,
    &data_ov001_020ad59c,
    0x00000001,
    &data_ov001_020ab618[0],
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000001,
    &data_ov001_020ad4f4,
    &data_ov001_020ad644[0],
    0x00000000,
    0x00000000,
    0x00000000,
};
Lay8 data_ov001_020ad59c = {
    0x00000000,
    &data_ov001_020ad4a8,
    0x00000000,
    0x00000000,
    0x00001000,
    0x00001000,
    0x00001000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000001,
    &data_ov001_020ab5fc[0],
    &data_ov001_020ab5f8[0],
    0x00000000,
};
Lay9 data_ov001_020ad5dc = {
    0x00000000,
    &data_ov001_020ad4b4,
    0x00000000,
    0x00000000,
    0x00001000,
    0x00001000,
    0x00001000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000001,
    &data_ov001_020ab608[0],
    &data_ov001_020ab60c[0],
    0x00000000,
    0x00000000,
};
