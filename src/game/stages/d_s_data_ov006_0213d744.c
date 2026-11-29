#include "types.h"

#pragma define_section sec_data_gap59 ".data.gap59"                                                \
                                      ".data.gap59"                                                \
                                      ".data.gap59" far_data
#pragma section sec_data_gap59 begin

typedef struct {
    u32 w[5];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sMCarlo2CardNcgByLanguage;

Lay0 sMCarlo2CardNcgByLanguage = {{
    0x000000ba,
    0x000000bc,
    0x000000b7,
    0x000000b8,
    0x000000b9,
}};

#pragma section sec_data_gap59 end
