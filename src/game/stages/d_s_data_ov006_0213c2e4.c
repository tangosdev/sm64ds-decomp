#include "types.h"

#pragma define_section sec_data_w13b814 ".data.w13b814"                                            \
                                        ".data.w13b814"                                            \
                                        ".data.w13b814" far_data
#pragma section sec_data_w13b814 begin

typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    void *f01c;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sCurlingAimMarkerSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI14dScMgCurling_c[];

Lay0 sCurlingAimMarkerSprites = {
    0x80004000, 0x00001008, 0x80204000, 0x0000100c,
    0x00000000, 0xffff0000, 0x00000000, &_ZTI14dScMgCurling_c[0],
};

#pragma section sec_data_w13b814 end
