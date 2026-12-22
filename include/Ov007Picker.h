#ifndef OV007_PICKER_H
#define OV007_PICKER_H

#include "types.h"
#include "Ov007StrokePath.h"
#include "Ov007Spring.h"

/* Reconstructed names and layout, not an original class identity. */

/* The overlay's 0xd8-byte camera (func_ov007_020c023c), defined in
 * Ov007Camera.h. Only a pointer is held here, so the tag stays incomplete. */
struct Ov007Camera;

/* The 0x20-byte picker parameters, data_ov007_020d7b60
 * (PickerScene_Create passes it to Picker_Create). */
typedef struct Ov007PickerParams {
    int pointMass; /* 0x00: Q12, each group's points (func_ov007_020c798c) */
    int damping;   /* 0x04: func_ov007_020c81a0's damping for every point */
    int minLen;    /* 0x08: pixels between appended points (Picker_AddPoint) */
    int maxLen;    /* 0x0c */
    int minTurn;   /* 0x10: degrees; a gentler turn drops the point */
    int word14;    /* 0x14: no reader found */
    /* 0x18: degrees; StrokePath_Simplify drops each point whose segment
     * turns by less than it (StrokePath_IsStraightAt), and a negative value
     * keeps every point (Picker_CommitStrokeAt) */
    int mergeAngle;
    /* 0x1c: Q12; a group closes when its ends are within its length times
     * this (Picker_BuildGroup) */
    int closeFactor;
} Ov007PickerParams;

typedef char Ov007PickerParams_size_must_be_0x20[sizeof(Ov007PickerParams) == 0x20 ? 1 : -1];

/* The 0xd0-byte touch picker that Picker_Create allocates and
 * Picker_Init resets. The player draws a stroke into `path`. Each
 * committed stroke becomes a group: a point list joined by spring links,
 * which Picker_StepSprings steps toward `pos`. */
typedef struct Ov007Picker {
    int word00; /* 0x00: no reader found */
    int mode;   /* 0x04: Picker_PickPoint switches on it (0 move, 1 drag, 2 link) */
    /* 0x08: committed strokes. Picker_CommitStroke commits the stroke as
     * group groupCount and counts it, Picker_ClearStrokes clears it */
    int groupCount;
    int maxGroups; /* 0x0c: Picker_CommitStroke stops committing at it */
    int maxPoints; /* 0x10: Picker_AddPoint stops appending at it */
    /* 0x14, medium confidence: Picker_LoadDrawing seeds it with
     * Picker_GetPointTotal's point total over the stroke and every group. Undo
     * and redo take a group's capacity out or put it back */
    int totalPoints;
    /* 0x18: three (stiffness, damping) pairs that Picker_StepSprings hands
     * to the spring steps: [0..1] func_ov007_020c7560 per point list, [2..3]
     * func_ov007_020c7b2c per groupLinks entry, [4..5] the same for
     * headLinks/tailLinks. One six-int row of data_ov007_020d7b80
     * (PickerScene_UpdatePicker) */
    int *springConstants;
    Ov007PickerParams *params; /* 0x1c */
    Ov007StrokePath *path;     /* 0x20: the stroke being drawn (StrokePath_Create) */
    /* 0x24: the path's points; Picker_AddPoint unprojects each appended
     * point into it through `camera` */
    VecFx32 *pathPoints;
    /* 0x28: per group, the points unprojected through camera
     * (Picker_BuildGroup); the springs move them */
    VecFx32 **groupPoints;
    VecFx32 **groupPointCopies;  /* 0x2c: per group, the rest copy of groupPoints */
    int word30;                  /* 0x30: Picker_Create clears it; no reader found */
    Ov007Link ***groupLinks;     /* 0x34: per group, one link per point from posPoint */
    Ov007StrokePath **groups;    /* 0x38: committed strokes (Picker_CommitStrokeAt) */
    Ov007PointList **pointLists; /* 0x3c: per group (func_ov007_020c798c) */
    /* 0x40: per group, the link Picker_BuildGroup appends after the
     * per-point ones; Picker_MeasureStrokeLinks measures it from the group's first
     * point to groupPointCopies[headLinkGroups[i]][headLinkPoints[i]] */
    Ov007Link **headLinks;
    Ov007Link **tailLinks;   /* 0x44: likewise from the group's last point */
    u16 *headLinkGroups;     /* 0x48: per group, 0xffff = unset */
    u16 *tailLinkGroups;     /* 0x4c */
    u16 *headLinkPoints;     /* 0x50 */
    u16 *tailLinkPoints;     /* 0x54 */
    int hitGroup;            /* 0x58: picked group, -1 = none */
    int hitIndex;            /* 0x5c: picked point in that group, -1 = none */
    VecFx32 hitOffset;       /* 0x60 */
    Ov007Follower *posPoint; /* 0x6c: func_ov007_020c844c's follower over pos */
    VecFx32 pos;             /* 0x70 */
    /* 0x7c: Picker_SaveRestPose snapshots pos here; func_ov007_020c5dec
     * copies it back, Picker_MeasureGroupLinks measures rest link lengths from it */
    VecFx32 restPos;
    /* 0x88: Picker_StepSprings adds it to pos for one simulation step and
     * then restores pos; PickerScene_UpdateMoveAnim sweeps it per menu state */
    VecFx32 posOffset;
    /* 0x94: func_ov007_020c844c's follower over anchorPos; `link`'s from end */
    Ov007Follower *anchorPoint;
    /* 0x98: Picker_MeasureAllGroupLinks copies pos into it; mode 2 of
     * Picker_PickPoint moves it to the hit point */
    VecFx32 anchorPos;
    Ov007Link *link;            /* 0xa4: func_ov007_020c80a4; from anchorPoint to posPoint */
    struct Ov007Camera *camera; /* 0xa8: Picker_AddPoint unprojects through it */
    /* 0xac/0xb0: the draw limit. Picker_DrawStrokesToLimit draws whole groups
     * before limitGroup, then that group's first limitIndex points;
     * Picker_PickPoint's flagged picks stop before it */
    int limitGroup;
    int limitIndex;
    s16 limitFraction; /* 0xb4: Q12 progress toward point limitIndex (Ov007Picker::AdvanceDrawLimit) */
    /* 0xb8/0xc4: the screen rectangle Ov007Picker::UpdateBounds unprojects; pos
     * (Picker_MoveHitPoint) and every point (Picker_StepSprings) are clamped
     * to it on x and y */
    VecFx32 boundsMin;
    VecFx32 boundsMax;
#ifdef __cplusplus
    int AdvanceDrawLimit(int x);
    void UpdateBounds();
#endif
} Ov007Picker;

typedef char Ov007Picker_size_must_be_0xd0[sizeof(Ov007Picker) == 0xd0 ? 1 : -1];
typedef char Ov007Picker_camera_must_be_at_0xa8[(int)&((Ov007Picker *)0)->camera == 0xa8 ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif

struct Ov007Camera;

void Picker_DrawStrokesToLimit(Ov007Picker *picker, int half, int a2, int a3);
int Picker_PullPointsToward(Ov007Picker *picker, VecFx32 *target, int pull, int snapRadius,
                            int reach, int scale);
void Picker_MoveHitPoint(Ov007Picker *picker, VecFx32 *src);
void Picker_MeasureStrokeLinksBlended(Ov007Picker *picker, int idx, int t);
void Picker_MeasureStrokeLinks(Ov007Picker *picker, int idx, int flag);
void Picker_MeasureAllStrokeLinks(Ov007Picker *picker, int flag);
void Picker_MeasureGroupLinks(Ov007Picker *picker, int idx, int flag);
void Picker_MeasureAllGroupLinks(Ov007Picker *picker, int flag);
int Picker_CommitStroke(Ov007Picker *picker);
int Picker_AddPoint(Ov007Picker *picker, int x, int y, int progress);
void Picker_Destroy(Ov007Picker *picker);
void Picker_ClearStrokes(Ov007Picker *picker, int flag);
void Picker_CommitStrokeAt(Ov007Picker *picker, int idx);
void Picker_FreeGroup(Ov007Picker *picker, int idx);
void Picker_BuildGroup(Ov007Picker *picker, int idx);
void Picker_LoadDrawing(Ov007Picker *picker, int count, const int *pointCounts, const void *xCoords,
                        const void *yCoords, const int *const *progressThresholds, int mode);
Ov007Picker *Picker_Create(int maxGroups, int maxPoints, int pathCapacity,
                           struct Ov007Camera *camera, void *params, void *springConstants);

#ifdef __cplusplus
}
#endif

#endif
