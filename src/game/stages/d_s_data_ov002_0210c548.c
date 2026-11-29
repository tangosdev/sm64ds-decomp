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
    u32 w[8];
} Lay6;
typedef struct {
    u32 w[8];
} Lay7;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
    void *f018;
    void *f01c;
} Lay8;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM13MM_SMALL_STARE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZN3OAM19MM_SMALL_STAR_FADEDE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZN3OAM14MM_SILVER_STARE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZN3OAM20MM_SILVER_STAR_FADEDE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 _ZN3OAM7MM_STARE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 _ZN3OAM13MM_STAR_FADEDE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 _ZN3OAM19MM_TRANSPARENT_STARE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 _ZN3OAM26MM_TRANSPARENT_STAR_BRIGHTE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 _ZN3OAM15MM_STAR_MARKERSE;

Lay0 _ZN3OAM13MM_SMALL_STARE = {{
    0x41f800f8,
    0xffff609e,
}};
Lay1 _ZN3OAM19MM_SMALL_STAR_FADEDE = {{
    0x41f800f8,
    0xffff709e,
}};
Lay2 _ZN3OAM14MM_SILVER_STARE = {{
    0x41f800f8,
    0xffff609c,
}};
Lay3 _ZN3OAM20MM_SILVER_STAR_FADEDE = {{
    0x41f800f8,
    0xffff709c,
}};
Lay4 _ZN3OAM7MM_STARE = {{
    0x81f000f0,
    0xffff6000,
}};
Lay5 _ZN3OAM13MM_STAR_FADEDE = {{
    0x81f000f0,
    0xffff7000,
}};
Lay6 _ZN3OAM19MM_TRANSPARENT_STARE = {{
    0x41f400f4,
    0x000060b3,
    0x000480f4,
    0x000060b5,
    0x01f44004,
    0x000060f3,
    0x00040004,
    0xffff60f5,
}};
Lay7 _ZN3OAM26MM_TRANSPARENT_STAR_BRIGHTE = {{
    0x41f400f4,
    0x000070b3,
    0x000480f4,
    0x000070b5,
    0x01f44004,
    0x000070f3,
    0x00040004,
    0xffff70f5,
}};
Lay8 _ZN3OAM15MM_STAR_MARKERSE = {
    &_ZN3OAM13MM_SMALL_STARE,
    &_ZN3OAM19MM_SMALL_STAR_FADEDE,
    &_ZN3OAM14MM_SILVER_STARE,
    &_ZN3OAM20MM_SILVER_STAR_FADEDE,
    &_ZN3OAM7MM_STARE,
    &_ZN3OAM13MM_STAR_FADEDE,
    &_ZN3OAM19MM_TRANSPARENT_STARE,
    &_ZN3OAM26MM_TRANSPARENT_STAR_BRIGHTE,
};

#pragma section sec_data_w10bb7c end
