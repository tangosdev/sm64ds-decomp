#include "Ov007Display.h"
#include "Ov007MenuMem.h"

/* The per-record frees; the long-branch veneers (OamList_Destroy,
 * BgList_Destroy, Transition_Destroy, func_ov007_020c3544,
 * func_ov007_020c338c, BgLayer_Destroy) all tail-call the menu's free
 * hook, func_ov007_020c3d1c. */
extern void OamList_Destroy(void *p);
extern void BgList_Destroy(void *p);
extern void Transition_Destroy(void *p);
extern void func_ov007_020c3544(void *p);
extern void func_ov007_020c338c(void *p);
extern void SpriteBank_Destroy(void *p);
extern void OamNode_Destroy(Ov007OamNode *node);
extern void BgLayer_Destroy(void *p);

/* Frees the display record and everything its tables hold. One untyped
 * `arr` walks all six tables: a typed local per table compiles to different
 * register choices in six words. */
void Display_Destroy(Ov007Display *d) {
    void **arr;
    int i;

    func_ov007_020c3d1c(d->oamMain);
    func_ov007_020c3d1c(d->oamSub);
    OamList_Destroy(d->oamListMain);
    OamList_Destroy(d->oamListSub);
    BgList_Destroy(d->bgListMain);
    BgList_Destroy(d->bgListSub);

    if (d->transitionCount > 0) {
        arr = (void **)d->transitions;
        for (i = 0; i < d->transitionCount; i++)
            if (arr[i])
                Transition_Destroy(arr[i]);
        func_ov007_020c3d1c(arr);
    }

    if (d->characterCount > 0) {
        arr = (void **)d->characters;
        for (i = 0; i < d->characterCount; i++)
            if (arr[i])
                func_ov007_020c3544(arr[i]);
        func_ov007_020c3d1c(arr);
    }

    if (d->paletteCount > 0) {
        arr = (void **)d->palettes;
        for (i = 0; i < d->paletteCount; i++)
            if (arr[i])
                func_ov007_020c338c(arr[i]);
        func_ov007_020c3d1c(arr);
    }

    if (d->spriteBankCount > 0) {
        arr = (void **)d->spriteBanks;
        for (i = 0; i < d->spriteBankCount; i++)
            if (arr[i])
                SpriteBank_Destroy(arr[i]);
        func_ov007_020c3d1c(arr);
    }

    if (d->oamNodeCount > 0) {
        arr = (void **)d->oamNodes;
        for (i = 0; i < d->oamNodeCount; i++)
            if (arr[i])
                OamNode_Destroy(arr[i]);
        func_ov007_020c3d1c(arr);
    }

    if (d->bgLayerCount > 0) {
        arr = (void **)d->bgLayers;
        for (i = 0; i < d->bgLayerCount; i++)
            if (arr[i])
                BgLayer_Destroy(arr[i]);
        func_ov007_020c3d1c(arr);
    }

    func_ov007_020c3d1c(d);
}
