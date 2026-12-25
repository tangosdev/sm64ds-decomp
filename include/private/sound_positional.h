#ifndef PRIVATE_SOUND_POSITIONAL_H
#define PRIVATE_SOUND_POSITIONAL_H

/* The positional sound helpers of src/engine/sound/Sound2.cpp
 * (0x02048528..0x020490b0) and the voice slots they hand out. They work
 * out a positioned sound's volume and pan from its distance to the
 * listener. src/engine/sound/Sound.cpp is their only caller. A position
 * is the sound's camera-space Vector3 (dActor_c::mCamSpacePos for an
 * actor), and none of these writes through it.
 *
 * Parameter types follow each definition. Parameters stay unnamed: a name
 * here takes an @NNN in every C++ includer. */

#include "types.h"
#include "nnsys/snd/player.h"

/* One voice slot: the sound handle and its last listener distance. */
typedef struct SoundSlot {
    NNSSndHandle handle;
    int dist;
} SoundSlot;

#ifdef __cplusplus
extern "C" {
#endif

/* Store the owner, clear the voice slots and select range mode 0. */
void InitSoundSlots(void *);

/* Select range modes 1, 2, 3, 4 and 6. */
void SetSoundRangeKpa(void);
void SetSoundRangeBombking(void);
void SetSoundRangeBtn(void);
void SetSoundRangeIwante(void);
void SetSoundRangeTrs(void);

/* Set the slot-9 voice count back to four. */
void SetSceneVoiceCountSurround(void);
void SetSceneVoiceCountHeadphone(void);
void SetSceneVoiceCountNormal(void);

/* Set a voice's volume from its distance and its pan from the position's x. */
void SetVolumeAndPanFromPos(NNSSndHandle *, const Vector3 *);
void SetVolumeAndPanFromPosAndSpeed(NNSSndHandle *, const Vector3 *, int);
void SetVolumePitchAndPanFromPosAndSpeed(NNSSndHandle *, const Vector3 *, int);
void SetSlotVolumeAndPan(SoundSlot *, const Vector3 *);
void SetBirdAndFallVolumeAndPan(NNSSndHandle *, const Vector3 *);
void SetTeresaVolumeAndPan(NNSSndHandle *, const Vector3 *);

/* Is the sound (kind, id) inside its audible range at this position? */
int IsSoundInRange(const Vector3 *, int, int);

/* Returns its first argument. */
int func_02048a18(int, int);

/* Pick a free (or the weakest) voice slot for the sound (kind, id), or 0. */
SoundSlot *AllocSoundSlot(const Vector3 *, int, int);

#ifdef __cplusplus
}
#endif

#endif
