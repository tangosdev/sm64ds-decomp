//cpp
/* leftovers:
 * - Source order stays highest address first. Reordering moves the run.
 * - areaID is s8 down the whole chain: LoadClsnAndObjects counts areas in
 *   a signed char, LoadObjects and the fifteen category loaders take it as
 *   s8, and dActor_c::Spawn's s8 area tail receives it unconverted.
 * - LoadTeleportSourceObjects stays a bottom-tested loop. A for
 *   reorders the compare.
 * - LoadExitObjects keeps the big-endian parameter assembly. A plain
 *   load would reverse the bytes.
 *
 * Fifteen category loaders, then LoadObjects, then
 * dScStage_c::LoadClsnAndObjects. ov002 .text 0x020fe190..0x020fea4c.
 */
#include "KuppaScript.h"
#include "decl_common.h"

#include "LVL_Overlay.h"
#include "dScStage_c.h"
#include "dActor_c.h"
#include "daPly_c.h"
#include "dCamera_c.h"
#include "dBgW.h"
#include "PathPtr.h"
#include "Vector3s.h"
#include "SaveData.h"

/* The old per-loader files disagreed on four externs. One TU can keep
 * one spelling of each. */
extern "C" {

/* gSaveBlock is the live save block; its first 0x44 bytes are the
 * current file. LoadEntranceObjects reads the character, LoadClsnAndObjects
 * flags2. */

/* gCurrentScene, the running scene, is the parent passed to dBase_c::Spawn. */
extern fBase_c *gCurrentScene;

extern u8 gNumPlayers;
extern u8 gCurrentStarId;
extern u8 gLocalPlayerId;
extern u8 gGameMode;
extern dCamera_c *gCamera;
extern void *gUnusedType13Objs;
extern daPly_c *gPlayers[];
extern u8 data_0209fc5c[];
extern unsigned int gStarCameraSettings;
extern u8 gPlayerHatCharacters[];

/* The loaders' lookup tables, all ov002 .data. sEntranceWipes is the
 * fader wipe per entrance kind (negative: none). sDoorVariants and
 * sDoorActorIds are indexed by door type: the variant daDoor_c and
 * daStarGate_c read from param bits 16..23, and the actor id (CH_ROOM,
 * DOOR or STAR_GATE). sObjToActorIdTable maps a level object id to its
 * actor id. */
/* The death-table ID the next spawned object gets: LoadClsnAndObjects zeroes
 * it, and every loader passes it, post-incremented, as Spawn's deathTableID.
 * The stored object is 2 bytes and the next symbol is 4 bytes later, so this
 * TU does not own that gap. */
extern s16 sNextDeathTableID;

/* fader wipe per entrance kind. Negative means no wipe. */
s8 sEntranceWipes[] = {
    -1, 5, 5, 6, 5, 5, -1, -1, 5, 5, -1, 5, 5, 5, 6, 0, 0, 0, 0, 0,
};

/* Door variant packed into param bits 16..23, indexed by door type. */
u8 sDoorVariants[] = {
    0, 0, 1, 2, 4, 6, 7, 8, 14, 0, 1, 2, 3, 3, 5, 15, 16, 17, 18, 9, 10, 11, 12, 13,
};

/* Actor id for each door type: CH_ROOM, DOOR, or STAR_GATE. */
u16 sDoorActorIds[] = {
    0x15c, 0x161, 0x161, 0x161, 0x161, 0x161, 0x161, 0x161, 0x161, 0x162, 0x162, 0x162,
    0x162, 0x161, 0x161, 0x161, 0x161, 0x161, 0x161, 0x161, 0x161, 0x161, 0x161, 0x161,
};

/* Level object id to actor id. Index 0x1ff is the minimap-change sentinel. */
u16 sObjToActorIdTable[] = {
    0x0bf, 0x0aa, 0x0ab, 0x0ac, 0x0ad, 0x0ae, 0x0af, 0x01d, 0x01e, 0x01f, 0x0db, 0x14d, 0x01c,
    0x0dc, 0x0dd, 0x0c8, 0x0c9, 0x0ca, 0x0c6, 0x0ce, 0x0b5, 0x0cb, 0x0cc, 0x00f, 0x010, 0x013,
    0x132, 0x01a, 0x0c2, 0x00e, 0x014, 0x015, 0x016, 0x017, 0x018, 0x019, 0x01b, 0x120, 0x121,
    0x122, 0x117, 0x11e, 0x133, 0x00b, 0x00c, 0x028, 0x043, 0x044, 0x151, 0x114, 0x0cf, 0x029,
    0x0d0, 0x157, 0x158, 0x150, 0x0bd, 0x0df, 0x0f9, 0x0fa, 0x0b1, 0x0b2, 0x0b3, 0x0b4, 0x0a4,
    0x0a5, 0x0a1, 0x0d1, 0x0d2, 0x0d3, 0x041, 0x09e, 0x09f, 0x0a0, 0x0b6, 0x0b7, 0x0b8, 0x127,
    0x128, 0x129, 0x0b9, 0x0ba, 0x0a6, 0x0a7, 0x11d, 0x0e1, 0x06c, 0x06d, 0x06e, 0x06f, 0x070,
    0x071, 0x072, 0x073, 0x074, 0x075, 0x076, 0x077, 0x078, 0x079, 0x07a, 0x057, 0x058, 0x055,
    0x056, 0x059, 0x05a, 0x05b, 0x07b, 0x07c, 0x07d, 0x07e, 0x07f, 0x080, 0x081, 0x084, 0x05c,
    0x066, 0x068, 0x069, 0x06a, 0x06b, 0x05e, 0x05f, 0x060, 0x061, 0x062, 0x063, 0x064, 0x065,
    0x046, 0x047, 0x048, 0x049, 0x04a, 0x04b, 0x04c, 0x04d, 0x050, 0x051, 0x052, 0x053, 0x054,
    0x0c4, 0x0c5, 0x0e2, 0x0ff, 0x104, 0x109, 0x105, 0x106, 0x107, 0x0c1, 0x10a, 0x067, 0x10b,
    0x10c, 0x100, 0x101, 0x102, 0x103, 0x10e, 0x110, 0x111, 0x112, 0x113, 0x0e3, 0x124, 0x125,
    0x126, 0x0e6, 0x040, 0x0e7, 0x027, 0x085, 0x086, 0x087, 0x089, 0x08a, 0x038, 0x039, 0x03a,
    0x03b, 0x03c, 0x03d, 0x03e, 0x12a, 0x12b, 0x12c, 0x0e8, 0x0de, 0x12d, 0x12e, 0x12f, 0x130,
    0x131, 0x02a, 0x02b, 0x02c, 0x02d, 0x02e, 0x02f, 0x030, 0x031, 0x032, 0x033, 0x034, 0x036,
    0x035, 0x037, 0x042, 0x08b, 0x08c, 0x08d, 0x08e, 0x08f, 0x090, 0x091, 0x092, 0x093, 0x094,
    0x095, 0x096, 0x098, 0x099, 0x09a, 0x09b, 0x09c, 0x022, 0x03f, 0x0e9, 0x020, 0x021, 0x083,
    0x0e4, 0x09d, 0x11c, 0x0bb, 0x0e5, 0x0ea, 0x0d7, 0x0d8, 0x135, 0x11f, 0x0eb, 0x0c0, 0x045,
    0x0ec, 0x136, 0x137, 0x0ed, 0x0ee, 0x0ef, 0x0f0, 0x10d, 0x04e, 0x04f, 0x0a8, 0x0a9, 0x138,
    0x139, 0x0f2, 0x13a, 0x13b, 0x13c, 0x13d, 0x13e, 0x13f, 0x140, 0x141, 0x142, 0x143, 0x144,
    0x024, 0x025, 0x026, 0x082, 0x11a, 0x11b, 0x0b0, 0x0f8, 0x0bc, 0x0cd, 0x0d4, 0x011, 0x012,
    0x145, 0x147, 0x148, 0x0d5, 0x0d9, 0x0da, 0x00d, 0x152, 0x146, 0x153, 0x154, 0x155, 0x156,
    0x0a2, 0x0a3, 0x0be, 0x115, 0x023, 0x149, 0x00a, 0x14a, 0x0d6, 0x163, 0x164, 0x0f3, 0x0f4,
    0x0fb, 0x0fc, 0x0fd, 0x165, 0x166, 0x0f5, 0x0f6, 0x0f7, 0x134, 0x119, 0x0c3, 0x15e, 0x15f,
    0x167,
};
}

void SetMinimapScaleObjs(short *entries, int count);
void SetMinimapTileObjs(unsigned short *entries, int count);
void SetFogObjs(char *entries, int count);
void SetTeleportDestObjs(void *entries, s32 count);
void SetViewObjs(void *entries, s32 count);
void StartEntranceFaderWipe(int index);
extern "C" {

/* dScStage_c::LoadClsnAndObjects' own callees. LoadFile is not in decl_common.h. */
struct KCL_File;
void *LoadFile(int handle);
}

/* LoadObjects dispatches through this table, indexed by object category. */
typedef void (*ObjectLoader)(LVL_Overlay::ObjSubTable &table, s8 areaID, u32 param);

/* The loaders test the game mode as a 0/1 value. */
static inline int IsGameMode(int mode) {
    return gGameMode == mode;
}

/* Game mode 0 with bit 0x80 of the current file's flags2 clear. */
static inline int IntroAllowed() {
    return IsGameMode(0) && (gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) == 0;
}

/* Spawn simple actors, or hand a minimap-change sentinel to
 * LoadMinimapChangeObject. Each SimpleEntry is 8 bytes: a packed `raw` word
 * (low 9 bits = actor-table index, high bits = param) and an s16 position.
 * There is no rotation; spawn passes NULL for it. raw == 0x1ff is the
 * minimap-change special case. The third parameter is part of the shared loader
 * signature and unused here. */
void LoadSimpleObjects(LVL_Overlay::ObjSubTable &table, s8 areaID, u32 param) {
    LVL_Overlay::SimpleEntry *entry = (LVL_Overlay::SimpleEntry *)table.entries;
    for (int objectIndex = 0; objectIndex < table.count; objectIndex++, entry++) {
        Vector3 position(entry->x << 12, entry->y << 12, entry->z << 12);
        u16 actorIndex = entry->raw & 0x1ff;
        int actorParam = entry->raw >> 9;
        if (actorIndex == 0x1ff) {
            LoadMinimapChangeObject(areaID, position.y, actorParam & 15);
        } else {
            dActor_c::Spawn(sObjToActorIdTable[actorIndex], actorParam, position, 0, areaID,
                            sNextDeathTableID++);
        }
    }
}

/* One actor per standard object entry. Each StandardEntry is 0x10 bytes: raw id
 * index into sObjToActorIdTable, s16 position (shifted left by 12 into fx32),
 * Vector3s rotation, u16 param. Each spawn takes the next death-table ID. The
 * third parameter is part of the shared loader signature and unused here. */
void LoadStandardObjects(LVL_Overlay::ObjSubTable &table, s8 areaID, u32 param) {
    LVL_Overlay::StandardEntry *entry = (LVL_Overlay::StandardEntry *)table.entries;
    for (int objectIndex = 0; objectIndex < table.count; objectIndex++, entry++) {
        u32 actorID = sObjToActorIdTable[entry->raw];
        Vector3 position(entry->x << 12, entry->y << 12, entry->z << 12);
        dActor_c::Spawn(actorID, entry->param, position, (const Vector3_16 *)&entry->rot, areaID,
                        sNextDeathTableID++);
    }
}

/* Spawn entrance actors and the entrance-controller dBase_c. Walks
 * StandardEntry records like LoadStandardObjects, but the third argument is an
 * entry index OFFSET into the table rather than a free parameter: the walk
 * starts at `entries + entranceIndex` and runs for gNumPlayers iterations, not table.count. */
void LoadEntranceObjects(LVL_Overlay::ObjSubTable &table, s8 areaID, u32 entranceIndex) {
    u32 entranceKind; /* declared first: at its first assignment it is 20 words off */
    LVL_Overlay::StandardEntry *entry = (LVL_Overlay::StandardEntry *)table.entries;
    entry->SetEntranceObjs(table.count);
    entry += entranceIndex;
    entranceKind = 0;
    int entranceId = 15;

    for (u8 playerIndex = 0; playerIndex < gNumPlayers; entry++, playerIndex++) {
        Vector3 pos(entry->x << 12, entry->y << 12, entry->z << 12);

        u16 param = entry->param;
        entranceKind = (param >> 7) & 15;

        int savedCharacter = gSaveBlock.file.mCharacter;
        int playerCharacter = gPlayerHatCharacters[playerIndex];
        if (IsGameMode(1)) {
            savedCharacter = 3;
            playerCharacter = 3;
        }
        u32 spawnParam =
            savedCharacter | (playerCharacter << 3) | (playerIndex << 6) | (entranceKind << 8);

        daPly_c *player =
            (daPly_c *)dActor_c::Spawn(sObjToActorIdTable[entry->raw], spawnParam, pos,
                                       (const Vector3_16 *)&entry->rot, param & 7, -1);

        if (data_0209fc5c[playerIndex] == 0)
            gPlayers[playerIndex] = 0;
        else
            gPlayers[playerIndex] = player;

        if (playerIndex == gLocalPlayerId)
            entranceId = (entry->param >> 3) & 15;
    }

    gCamera = (dCamera_c *)dBase_c::Spawn(0x14c, gCurrentScene, entranceId, 0);

    if (IsGameMode(2))
        return;

    if (entranceKind >= 19)
        entranceKind = 0;
    int wipeType = sEntranceWipes[entranceKind];
    if (wipeType < 0)
        return;

    StartEntranceFaderWipe(wipeType);
}

void LoadPathNodeObjects(LVL_Overlay::ObjSubTable &table, s8 areaID, u32 param) {
    PathPtr::SetNodeTable(table.entries);
}

void LoadPathObjects(LVL_Overlay::ObjSubTable &table, s8 areaID, u32 param) {
    PathPtr::SetPathTable((PathDef *)table.entries, table.count);
}

void LoadViewObjects(LVL_Overlay::ObjSubTable &table, s8 areaID, u32 param) {
    SetViewObjs(table.entries, table.count);
}

/* One teleport-source actor (id 0x15b) per entry. Simpler than its exit-loader
 * sibling in two ways visible in the record: the parameter is a plain u16 rather
 * than a big-endian byte quartet, and there is no rotation at all -- the spawn
 * call passes NULL for it. The record is 8 bytes against the exit record's 0xe. */
void LoadTeleportSourceObjects(LVL_Overlay::ObjSubTable &table, s8 areaID, u32 param) {
    LVL_Overlay::TeleportSourceEntry *entry = (LVL_Overlay::TeleportSourceEntry *)table.entries;

    for (s32 objectIndex = 0; objectIndex < table.count; objectIndex++, entry++) {
        Vector3 pos(entry->x << 12, entry->y << 12, entry->z << 12);

        dActor_c::Spawn(0x15b, entry->param, pos, 0, 0, -1);
    }
}

void LoadTeleportDestObjects(LVL_Overlay::ObjSubTable &table, s8 areaID, u32 param) {
    SetTeleportDestObjs(table.entries, table.count);
}

void LoadFogObjects(LVL_Overlay::ObjSubTable &table, s8 areaID, u32 param) {
    SetFogObjs((char *)table.entries, table.count);
}

/* One door actor per entry. The actor id and the high half of its parameter come
 * out of two small ov002 tables indexed by the low five bits of the record's
 * last halfword; the rotation is unpacked from two nibbles of param plus the
 * stored angle. */
void LoadDoorObjects(LVL_Overlay::ObjSubTable &table, s8 areaID, u32 param) {
    LVL_Overlay::DoorEntry *entry = (LVL_Overlay::DoorEntry *)table.entries;
    for (int objectIndex = 0; objectIndex < table.count; objectIndex++, entry++) {
        Vector3 pos(entry->x << 12, entry->y << 12, entry->z << 12);
        /* All three angles are computed before any is stored: member stores or
           an aggregate initializer are +4 bytes, a u16 param copy 11 words off. */
        Vector3_16 rot;
        s16 rx = (entry->param >> 8) & 15;
        s16 ry = entry->angle;
        s16 rz = (entry->param >> 12) & 15;
        rot.x = rx;
        rot.y = ry;
        rot.z = rz;
        int doorType = entry->type & 0x1f;
        u32 actorID = sDoorActorIds[doorType];
        u32 spawnParam = entry->param | (sDoorVariants[doorType] << 16);
        dActor_c::Spawn(actorID, spawnParam, pos, &rot, -1, -1);
    }
}

/* One exit actor (id 0x15d) per entry. Rotations are stored the same way as
 * positions and NEGATED -- both of them -- so a stored angle is the opposite of
 * the one the actor gets.
 *
 * THE PARAMETER WORD IS STORED BIG-ENDIAN: bytes 0x0a..0x0d assemble as
 * `(b[0] << 24) | (b[1] << 16) | (b[2] << 8) | b[3]`, which on a little-endian
 * machine is the reverse of a plain load. The ROM really does shift 0x0a by 24,
 * which is why the header keeps the field a four-byte array. */
void LoadExitObjects(LVL_Overlay::ObjSubTable &table, s8 areaID, u32 param) {
    LVL_Overlay::ExitEntry *entry = (LVL_Overlay::ExitEntry *)table.entries;

    for (int objectIndex = 0; objectIndex < table.count; objectIndex++, entry++) {
        Vector3 pos(entry->x << 12, entry->y << 12, entry->z << 12);

        Vector3s rot;
        rot.x = -entry->rotX;
        rot.y = -entry->rotY;

        dActor_c::Spawn(0x15d,
                        ((u32)entry->param[0] << 24) | ((u32)entry->param[1] << 16) |
                            ((u32)entry->param[2] << 8) | (u32)entry->param[3],
                        pos, (const Vector3_16 *)&rot, -1, -1);
    }
}

void LoadMinimapTileObjects(LVL_Overlay::ObjSubTable &table, s8 areaID, u32 param) {
    SetMinimapTileObjs((unsigned short *)table.entries, table.count);
}

void LoadMinimapScaleObjects(LVL_Overlay::ObjSubTable &table, s8 areaID, u32 param) {
    SetMinimapScaleObjs((short *)table.entries, table.count);
}

/* Stash the entry array's ADDRESS and do nothing with it. Not a mistake in the
 * recovery: the ROM really does store the pointer rather than walk it. Object
 * type 13 is unused in the shipped game, so the loader was reduced to a stub
 * that keeps the table around, which also explains why it reads no count. */
void LoadUnusedType13Objects(LVL_Overlay::ObjSubTable &table, s8 areaID, u32 param) {
    gUnusedType13Objs = table.entries;
}

/* Take the first word of the star-camera table and publish it. Reads no count,
 * unlike most of this family: it wants one value, not a list. */
void LoadStarCameraObjects(LVL_Overlay::ObjSubTable &table, s8 areaID, u32 param) {
    gStarCameraSettings = *(unsigned int *)table.entries;
}

/* Category index order, not source order. A zero slot would skip that category. */
extern "C" ObjectLoader sObjectLoaders[] = {
    LoadStandardObjects,       LoadEntranceObjects,     LoadPathNodeObjects,
    LoadPathObjects,           LoadViewObjects,         LoadSimpleObjects,
    LoadTeleportSourceObjects, LoadTeleportDestObjects, LoadFogObjects,
    LoadDoorObjects,           LoadExitObjects,         LoadMinimapTileObjects,
    LoadMinimapScaleObjects,   LoadUnusedType13Objects, LoadStarCameraObjects,
};

/* Walk the outer object table and dispatch each sub-table to the category
 * loader table at sObjectLoaders -- whose fifteen entries are exactly the
 * fifteen functions above.
 *
 * Count is a u16 at offset 0 (unlike ObjSubTable's u8 at offset 1). Each entry
 * is the 8-byte ObjSubTable its loader takes; its byte 0 packs a star filter in
 * the top three bits and a handler index in the low five. The entry is skipped
 * unless the filter is 0 or equal to the selected star at gCurrentStarId. */
void LoadObjects(LVL_Overlay::ObjTable &table, s8 areaID, u32 param) {
    LVL_Overlay::ObjSubTable *entry = (LVL_Overlay::ObjSubTable *)table.entries;
    for (int tableIndex = 0; tableIndex < table.count; tableIndex++) {
        u8 categoryAndStar = entry->categoryAndStar;
        int starFilter = (categoryAndStar >> 5) & 7;
        if (starFilter == 0 || starFilter == gCurrentStarId) {
            ObjectLoader loader = sObjectLoaders[categoryAndStar & 0x1f];
            if (loader != 0)
                loader(*entry, areaID, param);
        }
        entry++;
    }
}

/* Loads the collision mesh, runs the object tables, then decides
 * whether the intro cutscene plays. LoadObjects is in this TU, so the
 * call is by name. */
void dScStage_c::LoadClsnAndObjects(LVL_Overlay &overlay, u32 entranceIndex,
                                    dBgW_Kc &meshCollider) {
    PathPtr::SetNodeTable(0);
    PathPtr::SetPathTable(0, 0);

    if (overlay.kclFileId != 0) {
        KCL_File *collisionFile = static_cast<KCL_File *>(LoadFile(overlay.kclFileId));
        dBgW_Kc::UpdateFileOffsets(*collisionFile);
        meshCollider.SetFile(collisionFile, *overlay.clps);
        SetLevelYBounds(meshCollider.GetOctreeOriginY(), meshCollider.GetUnkOctreeY());
        meshCollider.Enable(0);
    }

    sNextDeathTableID = 0;
    LoadObjects(*overlay.objTable, -1, entranceIndex);

    LVL_Overlay::Area *area = overlay.areas;
    for (s8 areaIndex = 0; areaIndex < overlay.areaCount; areaIndex++, area++) {
        if (area->objTable != 0)
            LoadObjects(*area->objTable, areaIndex, entranceIndex);
    }

    int continuedKuppaScript = KuppaScript::ContinueIfNecessary();
    bool playIntro = IntroAllowed() && continuedKuppaScript == 0;

    if (!IsGameMode(2)) {
        dBase_c::Spawn(0x14f, gCurrentScene, 0, 0);
        if (!playIntro)
            dBase_c::Spawn(0x14e, gCurrentScene, 0, 0);
    }

    if (playIntro)
        KuppaScript::StartIntroCutscene();
}
