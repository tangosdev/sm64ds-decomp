#include "Ov007Spring.h"
#include "nitro/mi/memory.h"

/* Clears a point list func_ov007_020c798c has just allocated. */
void func_ov007_020c78b0(Ov007PointList *list) {
    MI_CpuClear32(list, sizeof(Ov007PointList));
}
