//cpp
/* arm9/dPa_c -- dPa_c::level_c's particle-callback family, folded from 23
 * legacy shards at .text 0x02021e40..0x020226d4. The run is the callback
 * class block the tree's `dPa_c` name already covers (RTTI _ZTSN5dPa_c7level_c..._cE
 * in config/arm9/symbols.txt): callback_c's two virtuals, simpleCallback_c's
 * pair plus its C1/C2 constructor pair, the scale/edStarKira leaf
 * constructors, and the address-named func_02022260 worker the edStarKira
 * update path funnels through. The span is bounded on both sides by
 * different classes: Particle_SysTracker_Contents ends at 0x02021e40 below,
 * and Particle::SetSelfDestructFlag begins at 0x020226d4 above.
 * mwccarm emits .text in reverse source order, so the definitions below run
 * ROM-descending; the roster reads ROM-ascending.
 *
 *   callback_c::SpawnParticles, callback_c::OnUpdate -- base no-ops.
 *   simpleCallback_c::C1/C2 -- one definition emits both variants.
 *   simpleCallback_c::SpawnParticles, simpleCallback_c::OnUpdate.
 *   scaleCallback_c::C1, scaleCallback_c::SpawnParticles,
 *     scaleCallback_c::OnUpdate.
 *   splashCallback_c::OnUpdate, bubbleCallback_c::OnUpdate,
 *     fitWaterSimpleCallback_c::OnUpdate.
 *   checkYoganCallback_c::SpawnParticles, checkYoganCallback_c::OnUpdate.
 *   edStarKiraCallback_c::C1, func_02022260, edStarKiraCallback_c::
 *     SpawnParticles, edStarKiraCallback_c::OnUpdate.
 *   checkWaterCallback_c::OnUpdate, checkWaterRippleCallback_c::OnUpdate,
 *     fitWaterCallback_c::OnUpdate, clipCallback_c::OnUpdate,
 *     cleanParticleCallback_c::OnUpdate.
 */

#include "dPa_c.h"
#include "Particle__System.h"
#include "dClipper.h"
#include "math/Matrix.h"
#include "dBgCh_Gnd.h"
#include "math/CalcLib.h"
#include "math/MtxStack.h"

extern "C" {
/* local extern: no header in include/ declares these (dClipper.h only
 * mentions the clipper instance, daPly_c.h only the water height). */
extern dClipper gClipper;
extern Matrix4x3 gViewMtx;
extern Matrix4x3 gInvViewMtx;
extern s32 gWaterHeight;
void ParticleTrack_UpdateAll(void *system, void *records, int count, u32 mask, void *callback);
/* This initializer's 0xc-byte layout is evidenced, but its original class
 * name is not. Keep that single unresolved ABI boundary explicit. */
void ParticleTrack_Clear(char *record);
}
extern "C" void SPLManager_Emit(Particle::Manager *manager, Particle::System *system);

void dPa_c::level_c::callback_c::SpawnParticles(Particle::System&)
{
}

int dPa_c::level_c::callback_c::OnUpdate(Particle::System&, bool)
{
    return 1;
}

/* Complete- and base-object constructors. One definition emits the C1/C2
 * pair; calls from derived callback construction identify 0x020226a4 as
 * C2 and the matching C1 variant lives at 0x02022680. */
dPa_c::level_c::simpleCallback_c::simpleCallback_c()
    : value(0)
{
}

void dPa_c::level_c::simpleCallback_c::SpawnParticles(
    Particle::System& system)
{
    system.stopGenerate = 1;
    system.emissionCountFractional = value;
    SPLManager_Emit(gParticleControl->mManager, &system);
}

int dPa_c::level_c::simpleCallback_c::OnUpdate(
    Particle::System& system, bool)
{
    value = system.emissionCountFractional;
    return 1;
}

/* Four dPa_c member calls identify the complete-object variant. The
 * compiler emits simpleCallback_c C2 and the scaleCallback_c vptr store;
 * the unused C2 twin is a homeless compiler copy with no ROM address. */
dPa_c::level_c::scaleCallback_c::scaleCallback_c()
    : scale(0x1000), velocity(0)
{
}

void dPa_c::level_c::scaleCallback_c::SpawnParticles(Particle::System& system)
{
    system.callbackScale = scale;
    system.initVelAxisAmplifier = velocity;
    simpleCallback_c::SpawnParticles(system);
    timer = 16;
}

int dPa_c::level_c::scaleCallback_c::OnUpdate(Particle::System& system,
                                               bool active)
{
    simpleCallback_c::OnUpdate(system, active);
    return DecIfAbove0_Byte(&timer) != 0;
}

int dPa_c::level_c::splashCallback_c::OnUpdate(
    Particle::System& system, bool active)
{
    Particle::ParticleNode *particle = system.particles.head;

    while (particle != 0) {
        const s32 x = particle->offsetAsr3.x + particle->positionAsr3.x;
        const s32 y = particle->offsetAsr3.y + particle->positionAsr3.y;
        const s32 z = particle->offsetAsr3.z + particle->positionAsr3.z;

        if (particle->velocityAsr3.y < 0 && (y << 3) < gWaterHeight) {
            particle->age = particle->lifetime;
            Particle::System::NewRipple(x << 3, gWaterHeight + 0x3000, z << 3);
        }
        particle = particle->next;
    }

    return simpleCallback_c::OnUpdate(system, active);
}

int dPa_c::level_c::bubbleCallback_c::OnUpdate(
    Particle::System& system, bool active)
{
    Particle::ParticleNode *particle = system.particles.head;

    while (particle != 0) {
        const s32 y = particle->offsetAsr3.y + particle->positionAsr3.y;
        const s32 x = particle->offsetAsr3.x + particle->positionAsr3.x;
        const s32 z = particle->offsetAsr3.z + particle->positionAsr3.z;

        if ((y << 3) > gWaterHeight) {
            particle->age = particle->lifetime;
            Particle::System::NewRipple(x << 3, gWaterHeight + 0x3000, z << 3);
        }
        particle = particle->next;
    }

    return simpleCallback_c::OnUpdate(system, active);
}

int dPa_c::level_c::fitWaterSimpleCallback_c::OnUpdate(
    Particle::System& system, bool active)
{
    s32 waterY;
    Particle::ParticleNode *particle;

    particle = system.particles.head;
    waterY = gWaterHeight >> 3;

    while (particle != 0) {
        particle->offsetAsr3.y = waterY - particle->positionAsr3.y;
        particle = particle->next;
    }

    return simpleCallback_c::OnUpdate(system, active);
}

void dPa_c::level_c::checkYoganCallback_c::SpawnParticles(
    Particle::System& system)
{
    simpleCallback_c::SpawnParticles(system);

    for (Particle::ParticleNode *particle = system.particles.head;
         particle != 0; particle = particle->next) {
        int sx = particle->offsetAsr3.x + particle->positionAsr3.x;
        int sy = particle->offsetAsr3.y + particle->positionAsr3.y;
        int sz = particle->offsetAsr3.z + particle->positionAsr3.z;
        dBgCh_Gnd rg;
        int vy = (sy << 3) + 0x12c000;
        Vector3 v;
        v.x = vy ? sx << 3 : sx << 3;
        v.y = vy;
        v.z = sz << 3;
        rg.SetObjAndPos(v, 0);
        if (rg.DetectClsn() == 0 || rg.surface.clps.GetSurfaceType() != 1) {
            particle->age = particle->lifetime;
        } else {
            particle->offsetAsr3.y =
                ((rg.clsnY + 0x7000) >> 3) - particle->positionAsr3.y;
        }
    }
}

int dPa_c::level_c::checkYoganCallback_c::OnUpdate(Particle::System& system,
                                                    bool active)
{
    if (!active && system.particles.head == 0)
        return 0;

    return simpleCallback_c::OnUpdate(system, active);
}

dPa_c::level_c::edStarKiraCallback_c::edStarKiraCallback_c()
{
    trackingRecordStorage_c *record = trackingRecords;
    int i = 0;
    do {
        ParticleTrack_Clear((char *)record);
        ++i;
        ++record;
    } while (i < 64);

    emissionCount = 0x1000;
    initVelPositionAmplifier = 0x200;
}

/* The projection ParticleTrack_UpdateAll runs for each tracked particle in place of
 * its default DefaultTrackProjection: the record's 2D point and its 20.12 scale. */
extern "C" void func_02022260(int *position, short *screenX, short *screenY, int *scale) {
    *screenX = position[0] >> 9;
    *screenY = position[1] >> 9;
    *scale = 0xfff;
}

void dPa_c::level_c::edStarKiraCallback_c::SpawnParticles(
    Particle::System& system)
{
    system.mDefinition->data->emissionCount = emissionCount;
    system.initVelPositionAmplifier = initVelPositionAmplifier;
    simpleCallback_c::SpawnParticles(system);
}

int dPa_c::level_c::edStarKiraCallback_c::OnUpdate(Particle::System& system,
                                                    bool active)
{
    ParticleTrack_UpdateAll(&system, trackingRecords, 0x40, 0, (void *)func_02022260);
    return simpleCallback_c::OnUpdate(system, active);
}

int dPa_c::level_c::checkWaterCallback_c::OnUpdate(
    Particle::System& system, bool active)
{
    Particle::ParticleNode *particle = system.particles.head;

    if (active) {
        system.stopGenerate = 0;
    } else {
        system.stopGenerate = 1;
        if (particle == 0)
            return 0;
    }

    while (particle != 0) {
        if (((particle->offsetAsr3.y + particle->positionAsr3.y) << 3) > gWaterHeight) {
            particle->age = particle->lifetime;
        }
        particle = particle->next;
    }
    return 1;
}

int dPa_c::level_c::checkWaterRippleCallback_c::OnUpdate(
    Particle::System& system, bool active)
{
    Particle::ParticleNode *particle = system.particles.head;

    if (active) {
        system.stopGenerate = 0;
    } else {
        system.stopGenerate = 1;
        if (particle == 0)
            return 0;
    }

    while (particle != 0) {
        s32 x = particle->offsetAsr3.x + particle->positionAsr3.x;
        s32 y = particle->offsetAsr3.y + particle->positionAsr3.y;
        s32 z = particle->offsetAsr3.z + particle->positionAsr3.z;

        if (particle->velocityAsr3.y < 0 && (y << 3) < gWaterHeight) {
            particle->age = particle->lifetime;
            Particle::System::NewRipple(x << 3, gWaterHeight + 0x3000, z << 3);
        }
        particle = particle->next;
    }
    return 1;
}

int dPa_c::level_c::fitWaterCallback_c::OnUpdate(
    Particle::System& system, bool active)
{
    Particle::ParticleNode *particle = system.particles.head;

    if (active) {
        system.stopGenerate = 0;
    } else {
        system.stopGenerate = 1;
        if (particle == 0)
            return 0;
    }

    const s32 waterY = (waterOffset + gWaterHeight) >> 3;
    while (particle != 0) {
        particle->offsetAsr3.y = waterY - particle->positionAsr3.y;
        particle = particle->next;
    }
    return 1;
}

int dPa_c::level_c::clipCallback_c::OnUpdate(
    Particle::System& system, bool active)
{
    Particle::ParticleNode *particle;
    Vector3 worldPos;
    Vector3 clipPos;
    Vector3 adjustment;
    int result;

    if (enabled == 0) {
        system.stopGenerate = 1;
        particle = system.particles.head;
        while (particle != 0) {
            particle->age = particle->lifetime;
            particle = particle->next;
        }
        return 1;
    }

    system.stopGenerate = 0;
    particle = system.particles.head;
    while (particle != 0) {
        worldPos.x = particle->offsetAsr3.x + particle->positionAsr3.x;
        worldPos.y = particle->offsetAsr3.y + particle->positionAsr3.y;
        worldPos.z = particle->offsetAsr3.z + particle->positionAsr3.z;

        result = gClipper.TransformAndClip(gViewMtx, worldPos, 0x8000, clipPos);
        if (result > 0x100000) {
            if (clipPos.y < -0x40000) {
                particle->age = particle->lifetime;
            } else {
                if (clipPos.y > 0x40000) {
                    clipPos.y -= 0x50000;
                } else if (clipPos.z > 0) {
                    clipPos.z -= 0x80000;
                } else {
                    clipPos.x = clipPos.x < 0 ? 0x20000 : -0x20000;
                }

                MTX_MultVec43(&clipPos, &gInvViewMtx, &adjustment);
                particle->offsetAsr3.x += adjustment.x - worldPos.x;
                particle->offsetAsr3.y += adjustment.y - worldPos.y;
                particle->offsetAsr3.z += adjustment.z - worldPos.z;
            }
        }
        particle = particle->next;
    }
    return 1;
}

int dPa_c::level_c::cleanParticleCallback_c::OnUpdate(
    Particle::System& system, bool done)
{
    Particle::ParticleNode *particle;

    if (!done) {
        particle = system.particles.head;
        while (particle != 0) {
            particle->age = particle->lifetime;
            return 0;
        }
    }
    return 1;
}
