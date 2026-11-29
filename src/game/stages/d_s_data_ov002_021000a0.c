#include "types.h"

/* ov002 rodata 0x021000a0..0x021000a8. The two model handles daYegg_c
 * selects. Kept apart from data_ov002_02100000 so the smaller object is
 * not sorted in front of it. */
struct SharedFilePtr;

extern struct SharedFilePtr data_ov002_0210e7d8;
extern struct SharedFilePtr data_ov002_0210e3a0;

struct SharedFilePtr *const data_ov002_021000a0[2] = {
    &data_ov002_0210e7d8,
    &data_ov002_0210e3a0,
};
