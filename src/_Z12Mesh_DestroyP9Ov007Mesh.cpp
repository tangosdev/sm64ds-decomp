//cpp
#include "Ov007Mesh.h"
#include "Ov007MenuMem.h"

/* Link_Destroy is a long-branch veneer to MenuMem_Free, the
 * free hook. */
extern "C" void Link_Destroy(void *p);
extern "C" void Grid_Destroy(Ov007Grid *grid);

/* Frees the mesh Mesh_Create builds: its buffers, every cell link,
 * the link table, the grid (Grid_Destroy) and the mesh itself. */
void Mesh_Destroy(Ov007Mesh *mesh) {
    MenuMem_Free(mesh->verts);
    MenuMem_Free(mesh->faceNormals);
    MenuMem_Free(mesh->vertexNormals);
    MenuMem_Free(mesh->texOffsetS);
    MenuMem_Free(mesh->texOffsetT);

    int i = 0;
    Ov007Grid *grid = mesh->grid;
    if ((grid->rows - 1) * (grid->columns - 1) > 0) {
        do {
            Link_Destroy(mesh->cellLinks[i]);
            i++;
            grid = mesh->grid;
        } while (i < (grid->rows - 1) * (grid->columns - 1));
    }
    MenuMem_Free(mesh->cellLinks);
    Grid_Destroy(mesh->grid);
    MenuMem_Free(mesh);
}
