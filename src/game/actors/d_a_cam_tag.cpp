//cpp
/* dCamera_c-tag position marker -- ov002/daCamTag_c.
 *
 * ROM RTTI names daCamTag_c; overlay_actors.md CAMERA_TAG(333). Ugly RTTI
 * name is final. mwccarm emits ordinary function sections in reverse source
 * order; keep the factory first. The inline destructor in daCamTag_c.h emits
 * retail D1 then D0 and no D2.
 *
 * All five overrides are stubs -- InitResources, Behavior, Render and
 * CleanupResources return 1, OnPendingDestroy is empty, and none reads
 * `this`. The class exists to BE somewhere: a dActor_c and nothing more,
 * marking a camera-trigger position other code queries. (N64 kept camera
 * triggers as static per-level structs; here they are instanced actors --
 * notes/archive/n64-decomp-cross-reference.md.)
 *
 * daCamTag_c_classInit is reconstructed (RTTI daCamTag_c, CAMERA_TAG
 * registry). Retail does not store that spelling. Historical alias
 * daCamTag_c_Spawn.
 *
 * g_profile_CAMERA_TAG is the 0x1c actor descriptor at ov002 0x02108518.
 * Retail does not store that spelling.
 */

#include "daCamTag_c.h"
#include "SpawnInfo.h"

daCamTag_c *daCamTag_c_classInit() {
    return new daCamTag_c();
}

extern "C" SpawnInfo<daCamTag_c> g_profile_CAMERA_TAG = {
    daCamTag_c_classInit,
    0x014d, /* behavior priority */
    0x0001, /* render priority */
    0,
    0,
    0,
    0,
    0,
};

int daCamTag_c::InitResources() {
    return 1;
}

int daCamTag_c::Behavior() {
    return 1;
}

int daCamTag_c::Render() {
    return 1;
}

void daCamTag_c::OnPendingDestroy() {}

int daCamTag_c::CleanupResources() {
    return 1;
}
