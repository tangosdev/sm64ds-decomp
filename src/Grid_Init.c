#include "Ov007Spring.h"

/* Clears a grid. */
void Grid_Init(Ov007Grid *grid) {
    grid->rows = 0;
    grid->columns = grid->rows;
    grid->columnLists = 0;
    grid->rowLists = grid->columnLists;
}
