#include "Ov007Spring.h"
#include "Ov007MenuMem.h"

extern void PointList_Destroy(Ov007PointList *list);

/* Frees a Grid_Create grid: every row list, then every column list
 * (PointList_Destroy), both list arrays and the grid itself. */
void Grid_Destroy(Ov007Grid *grid) {
    int i;
    for (i = 0; i < grid->rows; i++)
        PointList_Destroy(grid->rowLists[i]);
    for (i = 0; i < grid->columns; i++)
        PointList_Destroy(grid->columnLists[i]);
    func_ov007_020c3d1c(grid->rowLists);
    func_ov007_020c3d1c(grid->columnLists);
    func_ov007_020c3d1c(grid);
}
