#ifndef PRIVATE_BTA_FILE_H
#define PRIVATE_BTA_FILE_H

#include "types.h"

/* One texture-SRT component's keys: a single constant value at firstKey when
 * numKeys is 1, otherwise the value for frame f at firstKey + f. */
typedef struct BTAKeyRange {
    u16 numKeys;
    u16 firstKey;
} BTAKeyRange;

/* A material's texture-SRT animation, resolved by name to a BMD material
 * (PrepareTexSRTAnim) and applied to the runtime material record (UpdateTexSRTAnim). */
typedef struct BTAMaterialRecord {
    u16 materialId;
    u16 pad_02;
    char *name;
    BTAKeyRange scaleS;
    BTAKeyRange scaleT;
    BTAKeyRange rotation;
    BTAKeyRange transS;
    BTAKeyRange transT;
} BTAMaterialRecord;

/* Pointers in a BTA file are relative until UpdateFileOffsets rebases them.
 * The three key arrays are indexed by BTAKeyRange: scales and translations
 * are fx32, rotations are u16 angles. Layout read from PrepareTexSRTAnim and
 * UpdateTexSRTAnim; nothing past materialRecords is established, so do not size
 * or allocate this view. The key arrays are only read (UpdateTexSRTAnim); the
 * material records are not const because Prepare (PrepareTexSRTAnim) writes each
 * record's materialId. */
typedef struct BTA_File {
    u16 numFrames;
    u16 pad_02;
    const fx32 *keyScales;
    const u16 *keyRotations;
    const fx32 *keyTranslations;
    u16 numMaterialRecords;
    u16 pad_12;
    BTAMaterialRecord *materialRecords;
} BTA_File;

typedef char BTAMaterialRecord_size_must_be_0x1c[sizeof(BTAMaterialRecord) == 0x1c ? 1 : -1];

#endif
