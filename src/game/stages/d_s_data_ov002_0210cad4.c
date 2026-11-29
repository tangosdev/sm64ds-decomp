#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;
typedef struct {
    void *f000;
    void *f004;
} Lay2;
typedef struct {
    u32 w[2];
} Lay3;
typedef struct {
    u32 w[8];
} Lay4;
typedef struct {
    u32 w[14];
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM18MM_STAR_KEY_BRIGHTE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZN3OAM13MM_SPIKE_BOMBE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZN3OAM12MM_STAR_KEYSE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZN3OAM11MM_STAR_KEYE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 _ZN3OAM13LC_HIGH_SCOREE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 _ZN3OAM18LC_CONGRATULATIONSE;

Lay0 _ZN3OAM18MM_STAR_KEY_BRIGHTE = {{
    0x41f800f8,
    0xfffff112,
}};
Lay1 _ZN3OAM13MM_SPIKE_BOMBE = {{
    0x81f000f0,
    0xffffe114,
}};
Lay2 _ZN3OAM12MM_STAR_KEYSE = {
    &_ZN3OAM11MM_STAR_KEYE,
    &_ZN3OAM18MM_STAR_KEY_BRIGHTE,
};
Lay3 _ZN3OAM11MM_STAR_KEYE = {{
    0x41f800f8,
    0xffffe112,
}};
Lay4 _ZN3OAM13LC_HIGH_SCOREE = {{
    0x81c840f8,
    0x0000e192,
    0x81e840f8,
    0x0000e196,
    0x800840f8,
    0x0000e19a,
    0x402800f8,
    0xffffe19e,
}};
Lay5 _ZN3OAM18LC_CONGRATULATIONSE = {{
    0x81a440f8,
    0x0000e1c9,
    0x81c440f8,
    0x0000e1cd,
    0x81e440f8,
    0x0000e1d1,
    0x800440f8,
    0x0000e1d5,
    0x802440f8,
    0x0000e1d9,
    0x404400f8,
    0x0000e1dd,
    0x005480f8,
    0xffffe1df,
}};

#pragma section sec_data_w10bb7c end
