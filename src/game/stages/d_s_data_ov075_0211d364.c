#include "types.h"

#pragma define_section sec_data_entry_tail ".data.entry_tail"                                      \
                                           ".data.entry_tail"                                      \
                                           ".data.entry_tail" far_data
#pragma section sec_data_entry_tail begin

typedef struct {
    u32 w[4];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211d364;

#pragma explicit_zero_data on
Lay0 data_ov075_0211d364 = {0};
#pragma explicit_zero_data off

#pragma section sec_data_entry_tail end
