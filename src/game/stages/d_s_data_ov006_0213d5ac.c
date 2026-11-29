#include "types.h"

#pragma define_section sec_data_gap59 ".data.gap59"                                                \
                                      ".data.gap59"                                                \
                                      ".data.gap59" far_data
#pragma section sec_data_gap59 begin

typedef struct {
    void *f000;
    void *f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV18dMgMCarloCardObj_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN18dMgMCarloCardObj_c6RenderEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN18dMgMCarloCardObj_c6UpdateEi[];

Lay0 _ZTV18dMgMCarloCardObj_c = {
    &_ZN18dMgMCarloCardObj_c6RenderEv[0],
    &_ZN18dMgMCarloCardObj_c6UpdateEi[0],
};

#pragma section sec_data_gap59 end
