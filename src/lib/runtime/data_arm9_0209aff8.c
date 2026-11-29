#include "types.h"

typedef struct {
    u32 w[2];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 SDK_OVERLAY_DIGEST_END;

#pragma explicit_zero_data on
Lay0 SDK_OVERLAY_DIGEST_END = {0};
#pragma explicit_zero_data off
