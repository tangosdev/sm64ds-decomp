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

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV17dMgDilarCardObj_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dMgDilarCardObj_c6RenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dMgDilarCardObj_c6UpdateEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dMgDilarCardObj_c13GetOffscreenYEv[];

Lay0 _ZTV17dMgDilarCardObj_c = {
    &_ZN17dMgDilarCardObj_c6RenderEv[0],
    &_ZN17dMgDilarCardObj_c6UpdateEv[0],
    &_ZN17dMgDilarCardObj_c13GetOffscreenYEv[0],
};

#pragma section sec_data_w13b814 end
