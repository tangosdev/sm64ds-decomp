#include "Ov007Spring.h"
#include "nitro/mi/memory.h"

/* Clears a point list PointList_Create has just allocated. */
void PointList_Init(Ov007PointList *list) {
    MI_CpuClear32(list, sizeof(Ov007PointList));
}
