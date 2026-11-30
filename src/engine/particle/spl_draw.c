/* libspl spl_draw.c: per-particle draw routines and plane/rotation utilities. mwccarm emits reverse source order. */
#include "private/spl_internal.h"

/* Draw the unit quad in the XY plane (z = 0), with the texture repeated
 * 2^tileS by 2^tileT times. The particle draws pick it or SPLUtil_DrawXZPlane out of
 * sPlaneDrawingFunctions by the definition's polygon reference plane. The name is pret's SPL's
 * (that revision adds an offset). */
void SPLUtil_DrawXYPlane(int tileS, int tileT) {
    fx32 s = 0x1000 << tileS;
    fx32 t = 0x1000 << tileT;

    G3_Begin(GX_BEGIN_QUADS);
    G3_TexCoord(0, 0);
    G3_Vtx10(-0x1000, 0x1000, 0);
    G3_TexCoord(s, 0);
    G3_Vtx10(0x1000, 0x1000, 0);
    G3_TexCoord(s, t);
    G3_Vtx10(0x1000, -0x1000, 0);
    G3_TexCoord(0, t);
    G3_Vtx10(-0x1000, -0x1000, 0);
    G3_End();
}

/* Draw the unit quad in the XZ plane (y = 0), with the texture repeated
 * 2^tileS by 2^tileT times. The particle draws pick it or SPLUtil_DrawXYPlane out of
 * sPlaneDrawingFunctions by the definition's polygon reference plane. The name is pret's SPL's
 * (that revision adds an offset). */
void SPLUtil_DrawXZPlane(int tileS, int tileT) {
    fx32 s = 0x1000 << tileS;
    fx32 t = 0x1000 << tileT;

    G3_Begin(GX_BEGIN_QUADS);
    G3_TexCoord(0, 0);
    G3_Vtx10(-0x1000, 0, 0x1000);
    G3_TexCoord(s, 0);
    G3_Vtx10(0x1000, 0, 0x1000);
    G3_TexCoord(s, t);
    G3_Vtx10(0x1000, 0, -0x1000);
    G3_TexCoord(0, t);
    G3_Vtx10(-0x1000, 0, -0x1000);
    G3_End();
}

/* Build a rotation about the (1, 1, 1) diagonal from its sine and cosine:
 * 0x555 is 1/3 and 0x93d is sqrt(1/3) in 20.12. The particle draws pick it or
 * SPLUtil_RotateY out of sRotationFunctions. The name is pret's SPL's. */
void SPLUtil_RotateXYZ(int sin, int cos, MtxFx43 *mat) {
    int c = FX_MUL((0x1000 - cos), 0x555);
    int s = FX_MUL(sin, 0x93d);
    int diag;
    int plus = c + s;
    int minus = c - s;
    diag = c + cos;
    mat->m[0][0] = diag;
    mat->m[1][0] = plus;
    mat->m[2][0] = minus;
    mat->m[3][0] = 0;
    mat->m[0][1] = minus;
    mat->m[1][1] = diag;
    mat->m[2][1] = plus;
    mat->m[3][1] = 0;
    mat->m[0][2] = plus;
    mat->m[1][2] = minus;
    mat->m[2][2] = diag;
    mat->m[3][2] = 0;
}

/* Build a rotation about Y from its sine and cosine. The particle draws pick
 * it or SPLUtil_RotateXYZ out of sRotationFunctions by the definition's polygon
 * rotation axis. The name is pret's SPL's. */
void SPLUtil_RotateY(int sin, int cos, MtxFx43 *mat) {
    mat->m[0][0] = cos;
    mat->m[1][0] = 0;
    mat->m[2][0] = sin;
    mat->m[3][0] = 0;
    mat->m[0][1] = 0;
    mat->m[1][1] = 0x1000;
    mat->m[2][1] = 0;
    mat->m[3][1] = 0;
    mat->m[0][2] = -sin;
    mat->m[1][2] = 0;
    mat->m[2][2] = cos;
    mat->m[3][2] = 0;
}

/* Draw one particle as a camera-facing quad (draw type 0, SPLManager_DoDraw):
 * alpha and the next polygon ID into POLYGON_ATTR (nothing more when the
 * alpha is 0), move basePosition + offset into view space, then load a matrix
 * that rotates by the particle's angle about the view axis, scales by
 * scale * animScale (x by aspectRatio too) and translates there, set its
 * color and emit the XY-plane quad. The name is pret's SPL's;
 * SPLDraw_Child_Billboard is the child-particle twin. */
void SPLDraw_Billboard(ManagerView *mgr, ParticleElement *ptcl) {
    ParticleSystem *sys = mgr->mCurrentSystem;
    s16 aspectRatio = sys->mDefinition->data->aspectRatio;
    int alpha = (ptcl->visibility.baseAlpha * (ptcl->visibility.animAlpha + 1)) >> 5;
    const MtxFx43 *view = mgr->mDrawMatrix;
    VecFx32 trans;
    MtxFx43 mat;
    u32 v;
    int sx;
    int sy;

    v = sys->polygonIDs.current << 24;
    v |= mgr->mPolygonAttr | 0xc0;
    v |= alpha << 16;
    REG_POLYGON_ATTR = v;
    REG_POLYGON_ATTR;
    {
        PolygonIDs *ids = &sys->polygonIDs;
        ids->current++;
        if (sys->polygonIDs.current > sys->polygonIDs.max)
            ids->current = sys->polygonIDs.min;
    }

    if (alpha == 0)
        return;

    sy = FX_MUL(ptcl->scale, ptcl->animScale);
    trans.x = ptcl->offset.x + ptcl->basePosition.x;
    trans.y = ptcl->offset.y + ptcl->basePosition.y;
    trans.z = ptcl->offset.z + ptcl->basePosition.z;
    MTX_MultVec43(&trans, view, &trans);

    {
        int idx = ptcl->angle >> 4;
        int cos;
        int sin;

        sx = FX_MUL(sy, aspectRatio);
        cos = FX_CosIdx(idx);
        sin = FX_SinIdx(idx);

        /* the 4x3 rows: (cos, sin, 0) * sx, (-sin, cos, 0) * sy, (0, 0, 1),
         * then the view-space position */
        mat.m[0][0] = FX_MUL(cos, sx);
        mat.m[1][0] = FX_MUL(-sin, sy);
        mat.m[0][1] = FX_MUL(sin, sx);
        mat.m[3][0] = trans.x;
        mat.m[3][1] = trans.y;
        mat.m[2][2] = 0x1000;
        mat.m[3][2] = trans.z;
        mat.m[2][0] = 0;
        mat.m[1][1] = FX_MUL(cos, sy);
        mat.m[2][1] = 0;
        mat.m[0][2] = 0;
        mat.m[1][2] = 0;
        G3_Identity();
        G3_MultMtx43(&mat.m[0][0]);
    }

    G3_Color(ptcl->color);
    {
        PtclData *data = mgr->mCurrentSystem->mDefinition->data;
        /* Keep the retail u8 narrowing; passing these bitfields as int changes MWCC output. */
        SPLUtil_DrawXYPlane((u8)data->textureTileCountS, (u8)data->textureTileCountT);
    }
}

/* Draw one child particle as a camera-facing quad (child draw type 0,
 * SPLManager_DoDraw): SPLDraw_Billboard with the child record's tile counts. The
 * name is pret's SPL's. */
void SPLDraw_Child_Billboard(ManagerView *mgr, ParticleElement *ptcl) {
    ParticleSystem *sys = mgr->mCurrentSystem;
    s16 aspectRatio = sys->mDefinition->data->aspectRatio;
    int alpha = (ptcl->visibility.baseAlpha * (ptcl->visibility.animAlpha + 1)) >> 5;
    const MtxFx43 *view = mgr->mDrawMatrix;
    VecFx32 trans;
    MtxFx43 mat;
    u32 v;
    int sx;
    int sy;

    v = sys->polygonIDs.current << 24;
    v |= mgr->mPolygonAttr | 0xc0;
    v |= alpha << 16;
    REG_POLYGON_ATTR = v;
    REG_POLYGON_ATTR;
    {
        PolygonIDs *ids = &sys->polygonIDs;
        ids->current++;
        if (sys->polygonIDs.current > sys->polygonIDs.max)
            ids->current = sys->polygonIDs.min;
    }

    if (alpha == 0)
        return;

    sy = FX_MUL(ptcl->scale, ptcl->animScale);
    trans.x = ptcl->offset.x + ptcl->basePosition.x;
    trans.y = ptcl->offset.y + ptcl->basePosition.y;
    trans.z = ptcl->offset.z + ptcl->basePosition.z;
    MTX_MultVec43(&trans, view, &trans);

    {
        int idx = ptcl->angle >> 4;
        int cos;
        int sin;

        sx = FX_MUL(sy, aspectRatio);
        cos = FX_CosIdx(idx);
        sin = FX_SinIdx(idx);

        /* the 4x3 rows: (cos, sin, 0) * sx, (-sin, cos, 0) * sy, (0, 0, 1),
         * then the view-space position */
        mat.m[0][0] = FX_MUL(cos, sx);
        mat.m[1][0] = FX_MUL(-sin, sy);
        mat.m[0][1] = FX_MUL(sin, sx);
        mat.m[3][0] = trans.x;
        mat.m[3][1] = trans.y;
        mat.m[2][2] = 0x1000;
        mat.m[3][2] = trans.z;
        mat.m[2][0] = 0;
        mat.m[1][1] = FX_MUL(cos, sy);
        mat.m[2][1] = 0;
        mat.m[0][2] = 0;
        mat.m[1][2] = 0;
        G3_Identity();
        G3_MultMtx43(&mat.m[0][0]);
    }

    G3_Color(ptcl->color);
    {
        PtclChild *child = mgr->mCurrentSystem->mDefinition->child;
        /* Keep the retail u8 narrowing; passing these bitfields as int changes MWCC output. */
        SPLUtil_DrawXYPlane((u8)child->textureTileCountS, (u8)child->textureTileCountT);
    }
}

/* No header declares these. */

/* Draw one particle as a quad stretched along its flight (draw type 1,
 * SPLManager_DoDraw): alpha and the next polygon ID into POLYGON_ATTR (nothing
 * more when the alpha is 0); the quad's x axis is velocity x the view's z
 * axis turned into view space (nothing is drawn when they are parallel), y
 * at right angles to it, scaled by scale * animScale (x by aspectRatio too,
 * y stretched by dbbScale the more the particle flies across the view),
 * translated to basePosition + offset in view space; then its color and the
 * XY-plane quad. The name is pret's SPL's (pret's revision adds the
 * scale-animation axis and view-space cases);
 * SPLDraw_Child_DirectionalBillboard is the child-particle twin. */
void SPLDraw_DirectionalBillboard(ManagerView *mgr, ParticleElement *ptcl) {
    ParticleSystem *sys = mgr->mCurrentSystem;
    s16 aspectRatio = sys->mDefinition->data->aspectRatio;
    int alpha = (ptcl->visibility.baseAlpha * (ptcl->visibility.animAlpha + 1)) >> 5;
    const MtxFx43 *view = mgr->mDrawMatrix;
    VecFx32 velDir;
    VecFx32 trans;
    VecFx32 dir;
    VecFx32 look;
    MtxFx33 rot;
    MtxFx43 mat;
    u32 v;
    int sx;
    s64 sy; /* s64, not int: int does not match */

    v = sys->polygonIDs.current << 24;
    v |= mgr->mPolygonAttr | 0xc0;
    v |= alpha << 16;
    REG_POLYGON_ATTR = v;
    REG_POLYGON_ATTR;
    {
        PolygonIDs *ids = &sys->polygonIDs;
        ids->current++;
        if (sys->polygonIDs.current > sys->polygonIDs.max)
            ids->current = sys->polygonIDs.min;
    }

    if (alpha == 0)
        return;

    sy = FX_MUL(ptcl->scale, ptcl->animScale);
    trans.x = ptcl->offset.x + ptcl->basePosition.x;
    trans.y = ptcl->offset.y + ptcl->basePosition.y;
    trans.z = ptcl->offset.z + ptcl->basePosition.z;
    sx = FX_MUL((int)sy, aspectRatio);

    /* the quad's x axis: velocity x the view's z column, in view space */
    dir = ptcl->velocity;
    look.x = view->m[0][2];
    look.y = view->m[1][2];
    look.z = view->m[2][2];
    VEC_CrossProduct(&dir, &look, &dir);

    if (dir.x == 0 && dir.y == 0 && dir.z == 0)
        return;

    VEC_Normalize(&dir, &dir);
    MI_Copy36B(view, &rot);
    MTX_MultVec33(&dir, &rot, &dir);
    MTX_MultVec43(&trans, view, &trans);
    velDir = ptcl->velocity;
    VEC_Normalize(&velDir, &velDir);

    {
        /* |velocity . -view z|: 1 when the particle flies straight at the
         * camera, 0 across it; y stretches by (1 - that) * dbbScale + 1 */
        int dot = FX_MUL(velDir.x, -view->m[0][2]) + FX_MUL(velDir.y, -view->m[1][2]) +
                  FX_MUL(velDir.z, -view->m[2][2]);
        int side;
        int stretch;
        int sy2;
        if (dot < 0)
            dot = -dot;
        side = 0x1000 - dot;
        stretch = FX_MUL(side, (int)mgr->mCurrentSystem->mDefinition->data->dbbScale);
        sy2 = FX_MUL(sy, (stretch + 0x1000));

        mat.m[0][0] = FX_MUL(dir.x, sx);
        mat.m[2][2] = 0x1000;
        mat.m[3][0] = trans.x;
        mat.m[3][1] = trans.y;
        mat.m[3][2] = trans.z;
        mat.m[1][0] = FX_MUL(-dir.y, sy2);
        mat.m[0][1] = FX_MUL(dir.y, sx);
        mat.m[2][0] = 0;
        mat.m[1][1] = FX_MUL(dir.x, sy2);
        mat.m[2][1] = 0;
        mat.m[0][2] = 0;
        mat.m[1][2] = 0;
        G3_Identity();
        G3_MultMtx43(&mat.m[0][0]);
    }

    G3_Color(ptcl->color);
    {
        PtclData *data = mgr->mCurrentSystem->mDefinition->data;
        /* Keep the retail u8 narrowing; passing these bitfields as int changes MWCC output. */
        SPLUtil_DrawXYPlane((u8)data->textureTileCountS, (u8)data->textureTileCountT);
    }
}

/* No header declares these. */

/* Draw one child particle as a quad stretched along its flight (child draw
 * type 1, SPLManager_DoDraw): SPLDraw_DirectionalBillboard, still with the parent
 * header's aspect ratio and dbbScale, but the child record's tile counts.
 * The name is pret's SPL's. */
void SPLDraw_Child_DirectionalBillboard(ManagerView *mgr, ParticleElement *ptcl) {
    ParticleSystem *sys = mgr->mCurrentSystem;
    s16 aspectRatio = sys->mDefinition->data->aspectRatio;
    int alpha = (ptcl->visibility.baseAlpha * (ptcl->visibility.animAlpha + 1)) >> 5;
    const MtxFx43 *view = mgr->mDrawMatrix;
    VecFx32 velDir;
    VecFx32 trans;
    VecFx32 dir;
    VecFx32 look;
    MtxFx33 rot;
    MtxFx43 mat;
    u32 v;
    int sx;
    s64 sy; /* s64, not int: int does not match */

    v = sys->polygonIDs.current << 24;
    v |= mgr->mPolygonAttr | 0xc0;
    v |= alpha << 16;
    REG_POLYGON_ATTR = v;
    REG_POLYGON_ATTR;
    {
        PolygonIDs *ids = &sys->polygonIDs;
        ids->current++;
        if (sys->polygonIDs.current > sys->polygonIDs.max)
            ids->current = sys->polygonIDs.min;
    }

    if (alpha == 0)
        return;

    sy = FX_MUL(ptcl->scale, ptcl->animScale);
    trans.x = ptcl->offset.x + ptcl->basePosition.x;
    trans.y = ptcl->offset.y + ptcl->basePosition.y;
    trans.z = ptcl->offset.z + ptcl->basePosition.z;
    sx = FX_MUL((int)sy, aspectRatio);

    /* the quad's x axis: velocity x the view's z column, in view space */
    dir = ptcl->velocity;
    look.x = view->m[0][2];
    look.y = view->m[1][2];
    look.z = view->m[2][2];
    VEC_CrossProduct(&dir, &look, &dir);

    if (dir.x == 0 && dir.y == 0 && dir.z == 0)
        return;

    VEC_Normalize(&dir, &dir);
    MI_Copy36B(view, &rot);
    MTX_MultVec33(&dir, &rot, &dir);
    MTX_MultVec43(&trans, view, &trans);
    velDir = ptcl->velocity;
    VEC_Normalize(&velDir, &velDir);

    {
        /* |velocity . -view z|: 1 when the particle flies straight at the
         * camera, 0 across it; y stretches by (1 - that) * dbbScale + 1 */
        int dot = FX_MUL(velDir.x, -view->m[0][2]) + FX_MUL(velDir.y, -view->m[1][2]) +
                  FX_MUL(velDir.z, -view->m[2][2]);
        int side;
        int stretch;
        int sy2;
        if (dot < 0)
            dot = -dot;
        side = 0x1000 - dot;
        stretch = FX_MUL(side, (int)mgr->mCurrentSystem->mDefinition->data->dbbScale);
        sy2 = FX_MUL(sy, (stretch + 0x1000));

        mat.m[0][0] = FX_MUL(dir.x, sx);
        mat.m[2][2] = 0x1000;
        mat.m[3][0] = trans.x;
        mat.m[3][1] = trans.y;
        mat.m[3][2] = trans.z;
        mat.m[1][0] = FX_MUL(-dir.y, sy2);
        mat.m[0][1] = FX_MUL(dir.y, sx);
        mat.m[2][0] = 0;
        mat.m[1][1] = FX_MUL(dir.x, sy2);
        mat.m[2][1] = 0;
        mat.m[0][2] = 0;
        mat.m[1][2] = 0;
        G3_Identity();
        G3_MultMtx43(&mat.m[0][0]);
    }

    G3_Color(ptcl->color);
    {
        PtclChild *child = mgr->mCurrentSystem->mDefinition->child;
        /* Keep the retail u8 narrowing; passing these bitfields as int changes MWCC output. */
        SPLUtil_DrawXYPlane((u8)child->textureTileCountS, (u8)child->textureTileCountT);
    }
}

extern void MTX_Scale43_(Matrix4x3 *m, int sx, int sy, int sz); /* scale matrix */
extern void G3_LoadMtx43(void *m);                              /* load the 4x3 matrix */
extern void G3_MultMtx43(void *m);                              /* multiply by the 4x3 matrix */

/* Draw one particle as a textured quad (draw type 2, SPLManager_DoDraw): alpha
 * and the next polygon ID into POLYGON_ATTR (nothing more when the alpha is
 * 0), rotate by its angle about
 * the definition's axis, scale by scale * animScale (x by aspectRatio too),
 * translate to basePosition + offset, set its color and emit the quad in the
 * definition's plane. The name is pret's SPL's; SPLDraw_Child_Polygon
 * is the child-particle twin. */
void SPLDraw_Polygon(ManagerView *mgr, ParticleElement *ptcl) {
    ParticleSystem *sys = mgr->mCurrentSystem;
    int alpha = (ptcl->visibility.baseAlpha * (ptcl->visibility.animAlpha + 1)) >> 5;
    Matrix4x3 out;
    Matrix4x3 rot;
    Matrix4x3 scl;
    u32 v;

    v = sys->polygonIDs.current << 24;
    v |= mgr->mPolygonAttr | 0xc0;
    v |= alpha << 16;
    REG_POLYGON_ATTR = v;
    REG_POLYGON_ATTR;
    {
        PolygonIDs *ids = &sys->polygonIDs;
        ids->current++;
        if (sys->polygonIDs.current > sys->polygonIDs.max)
            ids->current = sys->polygonIDs.min;
    }

    if (alpha == 0)
        return;

    {
        PtclData *data = mgr->mCurrentSystem->mDefinition->data;
        int idx = ptcl->angle >> 4;
        sRotationFunctions[data->polygonRotAxis](FX_SinIdx(idx), FX_CosIdx(idx), &rot);
    }

    {
        PtclData *data = mgr->mCurrentSystem->mDefinition->data;
        int sy = FX_MUL(ptcl->scale, ptcl->animScale);
        int sx = FX_MUL(sy, data->aspectRatio);
        MTX_Scale43_(&scl, sx, sy, sy);
    }

    MTX_Concat43(&scl, &rot, &out);

    out.t.x = ptcl->offset.x + ptcl->basePosition.x;
    out.t.y = ptcl->offset.y + ptcl->basePosition.y;
    out.t.z = ptcl->offset.z + ptcl->basePosition.z;

    G3_LoadMtx43(mgr->mDrawMatrix);
    G3_MultMtx43(&out);

    G3_Color(ptcl->color);
    {
        PtclData *data = mgr->mCurrentSystem->mDefinition->data;
        sPlaneDrawingFunctions[data->polygonReferencePlane](data->textureTileCountS,
                                                            data->textureTileCountT);
    }
}

/* Draw one child particle as a textured quad (child draw type 2,
 * SPLManager_DoDraw): SPLDraw_Polygon with the child record's rotation axis, plane
 * and tile counts, and the rotation applied before the scale. The name is
 * pret's SPL's. */
void SPLDraw_Child_Polygon(ManagerView *mgr, ParticleElement *ptcl) {
    ParticleSystem *sys = mgr->mCurrentSystem;
    int alpha = (ptcl->visibility.baseAlpha * (ptcl->visibility.animAlpha + 1)) >> 5;
    Matrix4x3 out;
    Matrix4x3 rot;
    Matrix4x3 scl;
    u32 v;

    v = sys->polygonIDs.current << 24;
    v |= mgr->mPolygonAttr | 0xc0;
    v |= alpha << 16;
    REG_POLYGON_ATTR = v;
    REG_POLYGON_ATTR;
    {
        PolygonIDs *ids = &sys->polygonIDs;
        ids->current++;
        if (sys->polygonIDs.current > sys->polygonIDs.max)
            ids->current = sys->polygonIDs.min;
    }

    if (alpha == 0)
        return;

    {
        PtclChild *child = mgr->mCurrentSystem->mDefinition->child;
        int idx = ptcl->angle >> 4;
        sRotationFunctions[child->flags.polygonRotAxis](FX_SinIdx(idx), FX_CosIdx(idx), &rot);
    }

    {
        PtclDef *def = mgr->mCurrentSystem->mDefinition;
        int sy = FX_MUL(ptcl->scale, ptcl->animScale);
        s16 aspectRatio = def->data->aspectRatio;
        int sx = FX_MUL(sy, aspectRatio);
        MTX_Scale43_(&scl, sx, sy, sy);
    }

    MTX_Concat43(&rot, &scl, &out);

    out.t.x = ptcl->offset.x + ptcl->basePosition.x;
    out.t.y = ptcl->offset.y + ptcl->basePosition.y;
    out.t.z = ptcl->offset.z + ptcl->basePosition.z;

    G3_LoadMtx43(mgr->mDrawMatrix);
    G3_MultMtx43(&out);

    G3_Color(ptcl->color);
    {
        PtclChild *child = mgr->mCurrentSystem->mDefinition->child;
        sPlaneDrawingFunctions[child->flags.polygonReferencePlane](child->textureTileCountS,
                                                                   child->textureTileCountT);
    }
}

/* Polygon quads, indexed by the definition's polygon reference plane.
 * The helpers take int; the table's declared type is the header's. */
void (*sPlaneDrawingFunctions[])(u8, u8) = {
    (void (*)(u8, u8))SPLUtil_DrawXYPlane,
    (void (*)(u8, u8))SPLUtil_DrawXZPlane,
};

/* Polygon rotations, indexed by the definition's polygon rotation axis.
 * The helpers take MtxFx43 *; the table's declared type is the header's. */
void (*sRotationFunctions[])(int, int, void *) = {
    (void (*)(int, int, void *))SPLUtil_RotateY,
    (void (*)(int, int, void *))SPLUtil_RotateXYZ,
};
