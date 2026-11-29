#include "types.h"

#pragma define_section sec_data_w13b814 ".data.w13b814"                                            \
                                        ".data.w13b814"                                            \
                                        ".data.w13b814" far_data
#pragma section sec_data_w13b814 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    void *f018;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV12dMgCardObj_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sCardHandOrder;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN12dMgCardObj_c6RenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN12dMgCardObj_c6UpdateEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN12dMgCardObj_c13GetOffscreenYEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI17dMgDilarCardObj_c[];

Lay0 _ZTV12dMgCardObj_c = {
    &_ZN12dMgCardObj_c6RenderEv[0],
    &_ZN12dMgCardObj_c6UpdateEv[0],
    &_ZN12dMgCardObj_c13GetOffscreenYEv[0],
};
Lay1 sCardHandOrder = {
    0x00000000,
    0x00000001,
    0x00000002,
    0x00000003,
    0x00000004,
    0x00000000,
    &_ZTI17dMgDilarCardObj_c[0],
};

#pragma section sec_data_w13b814 end
