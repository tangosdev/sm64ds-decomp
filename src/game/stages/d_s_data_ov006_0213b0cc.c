#include "types.h"

#pragma define_section sec_data_gap48 ".data.gap48"                                                \
                                      ".data.gap48"                                                \
                                      ".data.gap48" far_data
#pragma section sec_data_gap48 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV16dMgJump3DMario_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN16dMgJump3DMario_c6GetPosEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN16dMgJump3DMario_c11GetVelocityEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN16dMgJump3DMario_c10IsLaunchedEv[];

Lay0 _ZTV16dMgJump3DMario_c = {
    &_ZN16dMgJump3DMario_c6GetPosEv[0],
    &_ZN16dMgJump3DMario_c11GetVelocityEv[0],
    &_ZN16dMgJump3DMario_c10IsLaunchedEv[0],
};

#pragma section sec_data_gap48 end
