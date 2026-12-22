#ifndef OV007_DISPLAY_H
#define OV007_DISPLAY_H

#include "types.h"
#include "Ov007BgLayer.h"
#include "Ov007OamNode.h"
#include "Ov007SpriteBank.h"
#include "Ov007Transition.h"

/* Reconstructed layouts and names, not recovered class identity: the ov007
 * menu's 2D display record and the graphics records its tables hold. */

/* The 8-byte palette record Palette_Create allocates and
 * Palette_CreateFromFile fills from a palette file. Palette_Load loads
 * its colours into palette RAM; Palette_Destroy frees it. */
typedef struct Ov007Palette {
    const u16 *colors; /* 0x00: BGR555 colours, 16-colour (0x20-byte) rows */
    u16 colorCount;    /* 0x04 */
    u8 reserved;       /* 0x06: cleared by Palette_Create; nothing in ov007 reads it */
} Ov007Palette;

/* The 0xc-byte character record CharRecord_Create allocates and
 * CharRecord_CreateFromFile fills from a character file. CharRecord_Load
 * loads its tiles into VRAM; CharRecord_Destroy frees it. */
typedef struct Ov007CharRecord {
    const void *tiles; /* 0x00 */
    int is8bpp;        /* 0x04: 0x40-byte tiles when set, else 0x20 */
    u8 width;          /* 0x08: in tiles */
    u8 height;         /* 0x09 */
    u8 reserved;       /* 0x0a: cleared by CharRecord_Create; nothing in ov007 reads it */
} Ov007CharRecord;

/* The 0x48-byte display record func_ov007_020b7594 builds: the manager's
 * +0x74 (Ov007Work::display). Each table's count sits in the word before
 * it, and Display_Destroy frees every table with its own record's free.
 * Display_AllocCharsAndPalettes (characters, palettes), Display_AllocBgLayers (BG
 * layers) and Display_AllocSpriteBanks (sprite banks) size four of the six
 * tables, and func_ov007_020b6d40 fills them. Nothing in ov007 sizes or
 * fills transitions or oamNodes; func_ov007_020b7594 zeroes them. Their
 * record types are inferred from Display_Destroy's frees. It frees
 * transitions with Transition_Destroy, the free ScreenFade_Destroy uses
 * on Transition_Create's record. It frees oamNodes with
 * OamNode_Destroy, the OAM node free ItemNode_Destroy also uses. */
typedef struct Ov007Display {
    /* 0x00/0x04: the OAM node lists (OamList_Create) drawn into the
     * main and sub OAM buffers; OamList_Append appends a node */
    Ov007OamList *oamListMain;
    Ov007OamList *oamListSub;
    /* 0x08/0x0c: BgList_Create's BG layer lists for engine bit 1
     * (main) and 2 (sub); BgList_Append appends a layer */
    Ov007BgList *bgListMain;
    Ov007BgList *bgListSub;
    /* 0x10/0x14: the 0x400-byte OAM buffers Display_UploadOam copies to
     * the main and sub OAM */
    void *oamMain;
    void *oamSub;
    int transitionCount;           /* 0x18 */
    Ov007Transition **transitions; /* 0x1c: Transition_Create records */
    int characterCount;            /* 0x20 */
    Ov007CharRecord **characters;  /* 0x24: CharRecord_CreateFromFile records */
    int paletteCount;              /* 0x28 */
    Ov007Palette **palettes;       /* 0x2c: Palette_CreateFromFile records */
    int bgLayerCount;              /* 0x30 */
    Ov007BgLayer **bgLayers;       /* 0x34: BgLayer_CreateFromFile layers */
    int spriteBankCount;           /* 0x38 */
    Ov007SpriteBank **spriteBanks; /* 0x3c: SpriteBank_CreateFromFile banks */
    int oamNodeCount;              /* 0x40 */
    Ov007OamNode **oamNodes;       /* 0x44: OamNode_Create nodes */
} Ov007Display;

typedef char Ov007Palette_size_must_be_0x8[sizeof(Ov007Palette) == 0x8 ? 1 : -1];
typedef char Ov007CharRecord_size_must_be_0xc[sizeof(Ov007CharRecord) == 0xc ? 1 : -1];
typedef char Ov007Display_size_must_be_0x48[sizeof(Ov007Display) == 0x48 ? 1 : -1];

#endif
