#include "types.h"

/* Fireball variant rows, ov002 rodata 0x02100320..0x0210035c.
 * 02100320 is the y offset added per param1 variant 0..4. 02100334 and
 * 02100348 are the trail and spark particle ids for those variants.
 * The three objects are the same size; this definition order is the
 * one the size heapsort emits in address order. */
const s32 data_ov002_02100334[5] = {0xa0, 0x105, 0x7f, 0xa0, 0xaf};
const fx32 data_ov002_02100320[5] = {0x78000, 0x46000, 0x82000, 0x78000, 0x6e000};
const s32 data_ov002_02100348[5] = {0xa1, 0x106, 0x80, 0xa1, 0xb0};
