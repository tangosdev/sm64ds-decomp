#ifndef OV007_BG_LAYER_H
#define OV007_BG_LAYER_H

#include "types.h"

/* Reconstructed layout and name, not recovered class identity (no RTTI, no
 * vtable; plain C helpers). The 0x38-byte BG layer record that
 * BgLayer_Create allocates and BgLayer_Init resets. Field roles
 * come from its readers: BgList_Upload (shows the list's layers),
 * BgLayer_Upload (screen upload and scroll), BgLayer_ScrollTo
 * (rebuilds screen from source) and BgList_Append (list append). */
typedef struct Ov007BgLayer {
    /* 0x00: BG 0..3; picks the BGnCNT/BGnHOFS registers and the screen loader
     * (BgLayer_Init resets it to -1, which no list shows) */
    int bg;
    int priority; /* 0x04: written into BGnCNT bits 0-1 */
    int visible;  /* 0x08: BgList_Upload shows the layer only while it is 1 */
    /* 0x0c: BgLayer_ScrollTo sets it after rebuilding screen;
     * BgLayer_Upload re-uploads screen while it is set, then clears it */
    int dirty;
    void *screen;     /* 0x10: uploaded to BG screen VRAM */
    void *source;     /* 0x14: BgLayer_ScrollTo rebuilds screen from it */
    int screenOffset; /* 0x18: the byte offset into BG screen VRAM */
    u16 width;        /* 0x1c: in tiles, the screen's row length */
    u16 height;       /* 0x1e: in tiles */
    int fineScrollX;  /* 0x20: Q12; BgLayer_ScrollTo keeps the sub-tile part of x, negated */
    int fineScrollY;  /* 0x24 */
    int scrollX;      /* 0x28: Q12; added to fineScrollX for BGnHOFS */
    int scrollY;      /* 0x2c */
    struct Ov007BgLayer *next; /* 0x30 */
    struct Ov007BgLayer *prev; /* 0x34 */
} Ov007BgLayer;

typedef char Ov007BgLayer_size_must_be_0x38[sizeof(Ov007BgLayer) == 0x38 ? 1 : -1];

/* The 0x10-byte BG layer list BgList_Create builds (the display
 * record's bgListMain/bgListSub). */
typedef struct Ov007BgList {
    int engines;        /* 0x00: &1 main engine, &2 sub */
    int mask;           /* 0x04: the BGs to show (BgList_Upload) */
    Ov007BgLayer *head; /* 0x08 */
    Ov007BgLayer *tail; /* 0x0c */
} Ov007BgList;

#endif
