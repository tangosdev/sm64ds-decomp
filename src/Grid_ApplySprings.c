#include "Ov007Spring.h"

extern void PointList_ApplySprings(Ov007PointList *list, int stiffness, int damping);

/* Runs PointList_ApplySprings's spring step along every row, then every
 * column. */
void Grid_ApplySprings(Ov007Grid *grid, int stiffness, int damping) {
    int i;
    for (i = 0; i < grid->rows; i++) {
        PointList_ApplySprings(grid->rowLists[i], stiffness, damping);
    }
    for (i = 0; i < grid->columns; i++) {
        PointList_ApplySprings(grid->columnLists[i], stiffness, damping);
    }
}
