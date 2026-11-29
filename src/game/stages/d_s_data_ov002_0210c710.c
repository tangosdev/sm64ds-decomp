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
    u32 w[2];
} Lay3;
typedef struct {
    u32 w[2];
} Lay4;
typedef struct {
    u32 w[2];
} Lay5;
typedef struct {
    u32 w[2];
} Lay6;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay7;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov002_0210c740;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov002_0210c738;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov002_0210c730;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZN3OAM25SMALL_ARROW_POINTING_LEFTE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 _ZN3OAM26SMALL_ARROW_POINTING_RIGHTE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 _ZN3OAM9TINY_STARE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 _ZN3OAM8MM_ARROWE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 _ZN3OAM12MM_CAP_ICONSE;

Lay0 data_ov002_0210c740 = {{
    0x41f800f8,
    0xffffa140,
}};
Lay1 data_ov002_0210c738 = {{
    0x41f800f8,
    0xffffb142,
}};
Lay2 data_ov002_0210c730 = {{
    0x41f800f8,
    0xffffc144,
}};
Lay3 _ZN3OAM25SMALL_ARROW_POINTING_LEFTE = {{
    0x41f800f8,
    0xfffff190,
}};
Lay4 _ZN3OAM26SMALL_ARROW_POINTING_RIGHTE = {{
    0x41f800f8,
    0xfffff1d0,
}};
Lay5 _ZN3OAM9TINY_STARE = {{
    0x41f800f8,
    0xfffff1d2,
}};
Lay6 _ZN3OAM8MM_ARROWE = {{
    0x41f800dc,
    0xfffff146,
}};
Lay7 _ZN3OAM12MM_CAP_ICONSE = {
    &data_ov002_0210c740,
    &data_ov002_0210c738,
    &data_ov002_0210c730,
};

#pragma section sec_data_w10bb7c end
