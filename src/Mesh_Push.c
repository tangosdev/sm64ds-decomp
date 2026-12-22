#include "Ov007Mesh.h"

/* Pushes grid point (i, j) along z, lerping pushMin..pushMax by t (Q12),
 * unless the point is held; MeshScene_Poke's pokes. */
void Mesh_Push(Ov007Mesh *mesh, int i, int j, int t) {
    Ov007Follower *lr;
    int lo, hi;
    int val;

    lr = mesh->grid->rowLists[j]->items[i];

    if (lr->flags & 1)
        return;

    hi = mesh->params.pushMax;
    lo = mesh->params.pushMin;

    if (t >= 0x1000) {
        val = hi;
    } else if (t <= 0) {
        val = lo;
    } else {
        val = (((s64)(0x1000 - t) * lo + (s64)t * hi) >> 12);
    }

    lr->force.z += val;
}
