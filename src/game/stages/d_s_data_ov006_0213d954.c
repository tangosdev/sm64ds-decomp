#include "types.h"

#pragma define_section sec_data_gap59 ".data.gap59"                                                \
                                      ".data.gap59"                                                \
                                      ".data.gap59" far_data
#pragma section sec_data_gap59 begin

typedef struct {
    u32 w[3];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sPachinkoPopScores;

Lay0 sPachinkoPopScores = {{
    0x00c80064,
    0x03200190,
    0x0c800640,
}};

#pragma section sec_data_gap59 end
