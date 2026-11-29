#include "types.h"

/* Five pointers between g_profile_KM3_DORIFU and the Dorifu vtable.
 * Collision file, CLPS block, model, collision file, CLPS block. */
struct ClsnFile;
struct ModelFile;
struct CLPS_Block;

extern struct ClsnFile gKm3Dan3CollisionFile;
extern struct CLPS_Block data_ov047_02111b94;
extern struct ModelFile gKm3Dan4ModelFile;
extern struct ClsnFile gKm3Dan4CollisionFile;
extern struct CLPS_Block data_ov047_02111bd4;

typedef struct {
    struct ClsnFile *dan3Collision;
    struct CLPS_Block *clpsA;
    struct ModelFile *dan4Model;
    struct ClsnFile *dan4Collision;
    struct CLPS_Block *clpsB;
} Km3DorifuFiles;

struct Km3DorifuFiles data_ov047_02112530 = {
    &gKm3Dan3CollisionFile,
    &data_ov047_02111b94,
    &gKm3Dan4ModelFile,
    &gKm3Dan4CollisionFile,
    &data_ov047_02111bd4,
};
