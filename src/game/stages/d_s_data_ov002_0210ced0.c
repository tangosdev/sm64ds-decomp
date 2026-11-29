#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    u32 w[6];
} Lay0;
typedef struct {
    u32 w[8];
} Lay1;
typedef struct {
    u32 w[8];
} Lay2;
typedef struct {
    u32 w[20];
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM16LC_HIGH_SCORE_ITE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZN3OAM21LC_CONGRATULATIONS_ITE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZN3OAM16LC_HIGH_SCORE_DEE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZN3OAM21LC_CONGRATULATIONS_DEE;

Lay0 _ZN3OAM16LC_HIGH_SCORE_ITE = {{
    0x81dc40f8,
    0x0000e197,
    0x81fc40f8,
    0x0000e19b,
    0x001c80f8,
    0xffffe19f,
}};
Lay1 _ZN3OAM21LC_CONGRATULATIONS_ITE = {{
    0x81c040f8,
    0x0000e1d0,
    0x81e040f8,
    0x0000e1d4,
    0x800040f8,
    0x0000e1d8,
    0x802040f8,
    0xffffe1dc,
}};
Lay2 _ZN3OAM16LC_HIGH_SCORE_DEE = {{
    0x81c840f8,
    0x0000e192,
    0x81e840f8,
    0x0000e196,
    0x800840f8,
    0x0000e19a,
    0x402800f8,
    0xffffe19e,
}};
Lay3 _ZN3OAM21LC_CONGRATULATIONS_DEE = {{
    0x818840f8, 0x0000e154, 0x41a800f8, 0x0000e158, 0x01b880f8, 0x0000e15a, 0x81c040f8,
    0x0000e1c9, 0x81e040f8, 0x0000e1cd, 0x800040f8, 0x0000e1d1, 0x802040f8, 0x0000e1d5,
    0x804040f8, 0x0000e1d9, 0x406000f8, 0x0000e1dd, 0x007080f8, 0xffffe1df,
}};

#pragma section sec_data_w10bb7c end
