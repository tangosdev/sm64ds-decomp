#include "Ov007Spring.h"

extern void PointList_BindLinks(void *list);

/* Binds the links of every row list, then every column list
 * (PointList_BindLinks). */
void Grid_BindLinks(Ov007Grid *grid) {
    int i;
    for (i = 0; i < grid->rows; i++) {
        PointList_BindLinks(grid->rowLists[i]);
    }
    for (i = 0; i < grid->columns; i++) {
        PointList_BindLinks(grid->columnLists[i]);
    }
}
