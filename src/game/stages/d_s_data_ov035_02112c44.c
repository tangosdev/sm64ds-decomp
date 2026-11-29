#include "types.h"

#pragma define_section sec_data_m11Rest ".data.m11Rest"                                            \
                                        ".data.m11Rest"                                            \
                                        ".data.m11Rest" far_data
#pragma section sec_data_m11Rest begin

typedef struct {
    void *f000;
    void *f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov035_02112c44;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c25OnAimedAtWithEggReturnVecEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dBgActor_c4KillEv[];

Lay0 data_ov035_02112c44 = {
    &_ZN8dActor_c25OnAimedAtWithEggReturnVecEv[0],
    &_ZN10dBgActor_c4KillEv[0],
};

#pragma section sec_data_m11Rest end
