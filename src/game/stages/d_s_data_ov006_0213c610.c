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
    void *f018;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sD3DOptionNcgByLanguage;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI14dScMgD3DBase_c[];

Lay0 sD3DOptionNcgByLanguage = {
    0x000000de,
    0x000000df,
    0x000000db,
    0x000000dc,
    0x000000dd,
    0x00000000,
    &_ZTI14dScMgD3DBase_c[0],
};

#pragma section sec_data_w13b814 end
