#include "types.h"

#pragma define_section sec_data_gap3 ".data.gap3"                                                  \
                                     ".data.gap3"                                                  \
                                     ".data.gap3" far_data
#pragma section sec_data_gap3 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov014_021148e0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c16OnPendingDestroyEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c9Virtual34Ejj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c9Virtual38Ejj[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c13OnHeapCreatedEv[];

Lay0 data_ov014_021148e0 = {
    &_ZN7fBase_c16OnPendingDestroyEv[0],
    &_ZN7fBase_c9Virtual34Ejj[0],
    &_ZN7fBase_c9Virtual38Ejj[0],
    &_ZN7fBase_c13OnHeapCreatedEv[0],
};

#pragma section sec_data_gap3 end
