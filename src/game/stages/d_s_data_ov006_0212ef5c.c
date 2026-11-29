#include "types.h"

#pragma define_section sec_rodata_sound_row_views ".rodata.sound_row_views"                        \
                                                  ".rodata.sound_row_views"                        \
                                                  ".rodata.sound_row_views" far_data
#pragma section sec_rodata_sound_row_views begin

typedef struct {
    u32 w[4];
} Lay0;
typedef struct {
    u32 w[4];
} Lay1;
typedef struct {
    u32 w[4];
} Lay2;
typedef struct {
    u32 w[4];
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSoundRowLengthAlt;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sSoundScrollRowLength;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sSoundScrollRowLengthAlt;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 sSoundRowLength;

Lay0 sSoundRowLengthAlt = {{
    0x00000004,
    0x00000004,
    0x00000005,
    0x00000005,
}};
Lay1 sSoundScrollRowLength = {{
    0x00000003,
    0x00000004,
    0x00000004,
    0x00000004,
}};
Lay2 sSoundScrollRowLengthAlt = {{
    0x00000004,
    0x00000004,
    0x00000005,
    0x00000005,
}};
Lay3 sSoundRowLength = {{
    0x00000003,
    0x00000004,
    0x00000004,
    0x00000004,
}};

#pragma section sec_rodata_sound_row_views end
