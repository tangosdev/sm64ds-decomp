/* Game particle tracking helpers: shared tracking records and the default projection. mwccarm emits reverse source order. */
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_cp.h"
#include "nitro/fx/fx_vec.h"
#include "private/spl_particle_views.h"
#include "types.h"

extern u32 gSPLRandomState;

/* The default projection for a tracked particle (ParticleTrack_UpdateAll): the
   screen x and y are the position's whole parts, y negated, and the
   weight is 0xfff. */
void DefaultTrackProjection(int *src, short *o1, short *o2, int *o3) {
    *o1 = (short)(src[0] >> 12);
    *o2 = (short)((-src[1]) >> 12);
    *o3 = 0xfff;
}

/* Clear one 0xc-byte particle tracking record (dPa_c's
 * edStarKiraCallback_c::trackingRecords, and the ov007 sprite list).
 * ParticleTrack_UpdateAll fills them: it binds a record to a particle, has the
 * projection callback (DefaultTrackProjection by default) write the screen x / y,
 * stores the callback's weight scaled by the particle's remaining life in
 * fade, keeps the caller's mask in flags bits 0-1 and marks bit 2 for a
 * record it updated this frame. */
typedef struct ParticleTrack {
    short x;             /* 0x00 */
    short y;             /* 0x02 */
    short fade;          /* 0x04 */
    unsigned char flags; /* 0x06 */
    unsigned char pad_07;
    void *particle; /* 0x08 */
} ParticleTrack;

void ParticleTrack_Clear(char *self) {
    ParticleTrack *rec = (ParticleTrack *)self;
    rec->flags &= ~3;
    rec->flags &= ~4;
    rec->fade = 0;
    rec->pad_07 = 0;
    rec->y = 0;
    rec->x = rec->y;
    rec->particle = 0;
}

/* spl_particle_views.h's record, spelled again so the declaration gate reads
 * TrackingRecord below as a struct tag */
typedef struct ParticleElement ParticleElement;
typedef struct TrackingRecord TrackingRecord;

/* One 0xc-byte tracking record (dPa_c's edStarKiraCallback_c::trackingRecords,
 * ParticleSprites_TrackParticles's TrackingRecord): the callback writes the
 * particle's 2D point into screenX/screenY and a 20.12 scale this function
 * multiplies by the particle's remaining life into lifeScale. */
struct TrackingRecord {
    short screenX;   /* 0x00 */
    short screenY;   /* 0x02 */
    short lifeScale; /* 0x04 */
    /* 0x06: bits 0-1 the mask the record was claimed with, bit 2 set while
     * this pass sees the particle */
    unsigned char flags;
    unsigned char pad_07;
    ParticleElement *particle; /* 0x08 -- the tracked particle, 0 = free */
};

typedef char ParticleElement_size_must_be_0x44[sizeof(ParticleElement) == 0x44 ? 1 : -1];
typedef char TrackingRecord_size_must_be_0xc[sizeof(TrackingRecord) == 0xc ? 1 : -1];

extern void DefaultTrackProjection(int *src, short *o1, short *o2, int *o3);

void ParticleTrack_UpdateAll(void *sys, TrackingRecord *buf, int count, unsigned int mask,
                             void *cb) {
    int sp[4];
    int i;
    int j;
    ParticleElement *walk;
    TrackingRecord *slot;
    TrackingRecord *p;
    int empty;
    unsigned char *fp6;
    void (*fn)(int *, short *, short *, int *);

    if (cb == 0)
        fn = DefaultTrackProjection;
    else
        fn = (void (*)(int *, short *, short *, int *))cb;

    walk = ((ParticleSystem *)sys)->particles.head;
    while (walk != 0) {
        slot = 0;
        empty = -1;

        for (i = 0; i < count; i++) {
            ParticleElement *n = buf[i].particle;

            if (n != 0) {
                if (walk == n) {
                    slot = &buf[i];
                    break;
                }
            } else if (empty == -1) {
                empty = i;
            }
        }

        if (slot == 0 && empty != -1 && mask < 4) {
            slot = &buf[empty];
            slot->particle = walk;
            fp6 = &slot->flags;
            *fp6 = ((*fp6 & ~3u) | (mask & 3u));
        }

        if (slot != 0) {
            int scale;

            scale = 0x1000 - FX_DivS32(walk->age << 12, walk->lifetime);

            sp[1] = walk->offset.x + walk->basePosition.x;
            sp[2] = walk->offset.y + walk->basePosition.y;
            sp[3] = walk->offset.z + walk->basePosition.z;

            fn(&sp[1], &slot->screenX, &slot->screenY, &sp[0]);

            slot->lifeScale = FX_MUL(sp[0], scale);
            fp6 = &slot->flags;
            *fp6 = (*fp6 | 4u);
        }

        walk = walk->next;
    }

    j = 0;
    p = buf;

    if (count <= 0)
        return;

    do {
        if ((((unsigned int)p->flags << 29) >> 31) == 0) {
            if (p->particle != 0)
                p->particle = 0;
        }

        fp6 = &p->flags;
        *fp6 = (*fp6 & ~4u);
        p++;
    } while (++j < count);
}
