#include "types.h"

#pragma define_section sec_data_gap7 ".data.gap7"                                                  \
                                     ".data.gap7"                                                  \
                                     ".data.gap7" far_data
#pragma section sec_data_gap7 begin

typedef struct {
    void *f000;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov036_02113b7c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c18AfterInitResourcesEj[];

Lay0 data_ov036_02113b7c = {
    &_ZN8dActor_c18AfterInitResourcesEj[0],
};

#pragma section sec_data_gap7 end
