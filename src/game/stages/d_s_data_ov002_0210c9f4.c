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
    u32 w[2];
} Lay2;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM15VS_RED_NUMBER_3E;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZN3OAM15VS_RED_NUMBER_2E;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZN3OAM15VS_RED_NUMBER_1E;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZN3OAM14VS_RED_NUMBERSE;

Lay0 _ZN3OAM15VS_RED_NUMBER_3E = {{
    0x81f000f0,
    0xffff2014,
}};
Lay1 _ZN3OAM15VS_RED_NUMBER_2E = {{
    0x81f000f0,
    0xffff2018,
}};
Lay2 _ZN3OAM15VS_RED_NUMBER_1E = {{
    0x81f000f0,
    0xffff201c,
}};
Lay3 _ZN3OAM14VS_RED_NUMBERSE = {
    &_ZN3OAM15VS_RED_NUMBER_3E,
    &_ZN3OAM15VS_RED_NUMBER_2E,
    &_ZN3OAM15VS_RED_NUMBER_1E,
};

#pragma section sec_data_w10bb7c end
