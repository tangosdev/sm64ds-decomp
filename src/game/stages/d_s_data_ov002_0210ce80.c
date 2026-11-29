#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    u32 w[4];
} Lay0;
typedef struct {
    u32 w[6];
} Lay1;
typedef struct {
    u32 w[10];
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM13TIME_FR_IT_ESE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZN3OAM16LC_HIGH_SCORE_ESE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZN3OAM21LC_CONGRATULATIONS_ESE;

Lay0 _ZN3OAM13TIME_FR_IT_ESE = {{
    0x81f040f8,
    0x0000915b,
    0x01e880f8,
    0xffff915a,
}};
Lay1 _ZN3OAM16LC_HIGH_SCORE_ESE = {{
    0x81dc40f8,
    0x0000e197,
    0x81fc40f8,
    0x0000e19b,
    0x001c80f8,
    0xffffe19f,
}};
Lay2 _ZN3OAM21LC_CONGRATULATIONS_ESE = {{
    0x81bc40f8,
    0x0000e1cf,
    0x81dc40f8,
    0x0000e1d3,
    0x81fc40f8,
    0x0000e1d7,
    0x801c40f8,
    0x0000e1db,
    0x003c80f8,
    0xffffe1df,
}};

#pragma section sec_data_w10bb7c end
