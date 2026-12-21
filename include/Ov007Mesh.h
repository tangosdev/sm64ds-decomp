#ifndef OV007_MESH_H
#define OV007_MESH_H

#include "types.h"
#include "common.h"
#include "Ov007Spring.h"
#include "Ov007MenuState.h"

/* Reconstructed names and layout, not an original class identity. */

/* The 0x18-byte mesh template (data_ov007_020d7cb0) that
 * Mesh_Create copies whole into the mesh. */
typedef struct Ov007MeshParams {
    int pointMass; /* 0x00: Q12, every grid point (Grid_Create) */
    /* 0x04/0x08: the mesh's spring, for the grid's rows and columns
     * (Grid_ApplySprings) and for each cell link's z (Link_ApplyOffsetSpringZ) */
    int stiffness;
    int damping;
    /* 0x0c/0x10: the z force Mesh_Push adds to a poked point, at
     * strength 0 and at full strength (0x1000) */
    int pushMin;
    int pushMax;
    int restZ; /* 0x14: the z Mesh_Create builds every point at */
} Ov007MeshParams;

typedef char Ov007MeshParams_size_must_be_0x18[sizeof(Ov007MeshParams) == 0x18 ? 1 : -1];

struct Ov007Camera;

/* The 0x38-byte grid mesh that Mesh_Create builds and
 * Mesh_Destroy frees (sMeshScene[0]): a grid of spring
 * points with a link across each cell's diagonal, and the normals and
 * texture scratch Mesh_Draw draws it with. */
typedef struct Ov007Mesh {
    VecFx32 *verts;  /* 0x00: one per grid point; each grid point's target */
    Ov007Grid *grid; /* 0x04: Grid_Create */
    /* 0x08: one Link_Create link per cell, (columns - 1) *
     * (rows - 1) of them */
    Ov007Link **cellLinks;
    Ov007MeshParams params; /* 0x0c */
    s16 cellWidth;          /* 0x24: column spacing */
    s16 cellHeight;         /* 0x26: row spacing */
    /* 0x28: two per cell, one per triangle (ComputeFaceNormals) */
    Vector3_16 *faceNormals;
    Vector3_16 *vertexNormals; /* 0x2c: one per point (ComputeVertexNormal) */
    int *texOffsetS;           /* 0x30: DrawGridTexturedStrips's per-column tu scratch */
    int *texOffsetT;           /* 0x34: its tv scratch */
#ifdef __cplusplus
    int PickPoint(struct Ov007Camera *camera, int x, int y, int maxDist);
#endif
} Ov007Mesh;

typedef char Ov007Mesh_size_must_be_0x38[sizeof(Ov007Mesh) == 0x38 ? 1 : -1];

/* The 0x2c-byte texture record Ov007Texture::Init fills (see unit020c1404). */
struct Ov007Texture;

/* The 0x34-byte material MeshMaterial_Create copies from a template
 * (sMeshScene[1] and [2]) and Mesh_Draw draws the mesh
 * with. */
typedef struct Ov007MeshMaterial {
    struct Ov007Texture *texture; /* 0x00: one of Ov007Work's textures, or none */
    s32 texS;                     /* 0x04: DrawGridTexturedStrips u0 */
    s32 texT;                     /* 0x08: v0 */
    s32 warpS;       /* 0x0c: Q12; times cellWidth, how far a normal's x shifts the texcoord */
    s32 warpT;       /* 0x10: likewise for y and cellHeight */
    s32 tilesS;      /* 0x14: texture widths across the mesh */
    s32 tilesT;      /* 0x18: texture heights down it */
    s32 texRepeat;   /* 0x1c: Ov007Texture::BindTexels `repeat` */
    s32 texColor0;   /* 0x20: Ov007Texture::BindTexels `color0` */
    s32 alpha;       /* 0x24: POLYGON_ATTR bits 16-20; 0x1f = opaque */
    u16 diffuse;     /* 0x28: DIF_AMB low half; 0x7fff = white */
    u16 ambient;     /* 0x2a: DIF_AMB high half */
    s32 polygonMode; /* 0x2c: POLYGON_ATTR bits 4-5 */
    s32 polygonId;   /* 0x30: POLYGON_ATTR bits 24-29 */
} Ov007MeshMaterial;

typedef char Ov007MeshMaterial_size_must_be_0x34[sizeof(Ov007MeshMaterial) == 0x34 ? 1 : -1];

/* data_ov007_020d7c9c, the wave template; chances are per mille. */
typedef struct Ov007MeshWaveParams {
    int speed;      /* 0x00: phase advance per tick of the wave's state */
    int spread;     /* 0x04: phase across one whole row or column */
    int amplitude;  /* 0x08: Q12, times the sine */
    u16 minIdle;    /* 0x0c: ticks a wave stays idle (-1) before it may re-roll */
    u16 keepChance; /* 0x0e: chance each tick a running wave keeps pushing */
    u16 idleChance; /* 0x10: chance a re-roll goes idle instead of picking a line */
} Ov007MeshWaveParams;

/* data_ov007_020d7c9c runs 0x14 bytes to the next symbol. */
typedef char Ov007MeshWaveParams_size_must_be_0x14[sizeof(Ov007MeshWaveParams) == 0x14 ? 1 : -1];

/* The 0x1c-byte record MeshWave_Create builds and MeshWave_Update
 * ticks: waves[0] runs down a mesh column and waves[1] along a row (2 and 3
 * are ticked but drive nothing). Each wave's currentState is its column or
 * row, -1 when idle, and its stateTicks the sine's time. */
typedef struct Ov007MeshWave {
    int frame;                   /* 0x00: MeshWave_Update counts it up every call */
    int delay;                   /* 0x04: no wave runs until it counts down to 0 */
    Ov007MenuState *waves[4];    /* 0x08: MenuState_Create(-2) */
    const Ov007MeshWaveParams *params; /* 0x18: MeshWave_Create's argument */
} Ov007MeshWave;

typedef char Ov007MeshWave_size_must_be_0x1c[sizeof(Ov007MeshWave) == 0x1c ? 1 : -1];

#endif
