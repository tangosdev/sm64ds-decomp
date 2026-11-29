#include "types.h"

#pragma define_section sec_data_afterDossy ".data.afterDossy"                                      \
                                           ".data.afterDossy"                                      \
                                           ".data.afterDossy" far_data
#pragma section sec_data_afterDossy begin

typedef struct {
    u32 w[5];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS16daObjCtMecha09_c;

Lay0 _ZTS16daObjCtMecha09_c = {{
    0x61643631,
    0x436a624f,
    0x63654d74,
    0x39306168,
    0x0000635f,
}};

#pragma section sec_data_afterDossy end
