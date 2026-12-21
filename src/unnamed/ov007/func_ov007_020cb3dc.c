#include "Ov007Mesh.h"

extern void ComputeFaceNormals(Vector3_16 *out, int w, int h, const VecFx32 *points, s16 cellWidth,
                               s16 cellHeight);
extern void ComputeVertexNormal(s16 *p, s16 *nrm, int w1, int h1, int x, int y);
extern void NormalizeVec16Array(Vector3_16 *v, int count, int clamp);

/* Recomputes the mesh's normals: the face normals of every cell
 * (ComputeFaceNormals), then each point's normal from the faces around it
 * (ComputeVertexNormal), and flushes the point normals with
 * NormalizeVec16Array. */
void func_ov007_020cb3dc(Ov007Mesh *mesh) {
    int x, y;
    Ov007Grid *grid = mesh->grid;
    int w1 = grid->columns - 1;
    int h1 = grid->rows - 1;
    Vector3_16 *p;

    ComputeFaceNormals(mesh->faceNormals, w1, h1, mesh->verts, mesh->cellWidth, mesh->cellHeight);

    p = mesh->vertexNormals;
    for (y = 0; y < mesh->grid->rows; y++) {
        for (x = 0; x < mesh->grid->columns; x++) {
            ComputeVertexNormal((s16 *)p, (s16 *)mesh->faceNormals, w1, h1, x, y);
            p++;
        }
    }

    NormalizeVec16Array(mesh->vertexNormals, mesh->grid->columns * mesh->grid->rows, 1);
}
