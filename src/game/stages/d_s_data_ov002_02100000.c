#include "types.h"

/* ov002 rodata 0x02100000..0x021000a0. Pointers to the ending animation
 * handles. The 8-byte tail at 0x021000a0 is a separate object: a 0xa0
 * object then an 8-byte one would invert under the size heapsort. */
struct SharedFilePtr;

extern struct SharedFilePtr gEdLookLeftAnimationFile;
extern struct SharedFilePtr gLEdLookMarioAnimationFile;
extern struct SharedFilePtr gEdLookLeftWaitAnimationFile;
extern struct SharedFilePtr gLEdLookMWaitAnimationFile;
extern struct SharedFilePtr gEdLookLeftEndAnimationFile;
extern struct SharedFilePtr gEdNodAnimationFile;
extern struct SharedFilePtr gEdPutupWaitAnimationFile;
extern struct SharedFilePtr gLEdLookupWaitAnimationFile;
extern struct SharedFilePtr gWEdLookupWaitAnimationFile;
extern struct SharedFilePtr gYEdLookupWaitAnimationFile;
extern struct SharedFilePtr gEdCapOffAnimationFile;
extern struct SharedFilePtr gLEdCapOffAnimationFile;
extern struct SharedFilePtr gWEdCapOffAnimationFile;
extern struct SharedFilePtr gEdCapOffWaitAnimationFile;
extern struct SharedFilePtr gLEdCapOffWaitAnimationFile;
extern struct SharedFilePtr gWEdCapOffWaitAnimationFile;
extern struct SharedFilePtr gYEdShyToWaitAnimationFile;
extern struct SharedFilePtr gEdWaveAnimationFile;
extern struct SharedFilePtr gWEdWaveAnimationFile;
extern struct SharedFilePtr gEdFlyStartAnimationFile;
extern struct SharedFilePtr gYEdLookCamAnimationFile;
extern struct SharedFilePtr gEdFlyAnimationFile;
extern struct SharedFilePtr gYEdTurnAnimationFile;

struct SharedFilePtr *const data_ov002_02100000[40] = {
    &gEdLookLeftAnimationFile,    &gLEdLookMarioAnimationFile,   &gLEdLookMarioAnimationFile,
    &gLEdLookMarioAnimationFile,  &gEdLookLeftWaitAnimationFile, &gLEdLookMWaitAnimationFile,
    &gLEdLookMWaitAnimationFile,  &gLEdLookMWaitAnimationFile,   &gEdLookLeftEndAnimationFile,
    &gEdLookLeftEndAnimationFile, &gEdLookLeftEndAnimationFile,  &gEdLookLeftEndAnimationFile,
    &gEdNodAnimationFile,         &gEdNodAnimationFile,          &gEdNodAnimationFile,
    &gEdNodAnimationFile,         &gEdPutupWaitAnimationFile,    &gLEdLookupWaitAnimationFile,
    &gWEdLookupWaitAnimationFile, &gYEdLookupWaitAnimationFile,  &gEdCapOffAnimationFile,
    &gLEdCapOffAnimationFile,     &gWEdCapOffAnimationFile,      &gEdCapOffAnimationFile,
    &gEdCapOffWaitAnimationFile,  &gLEdCapOffWaitAnimationFile,  &gWEdCapOffWaitAnimationFile,
    &gYEdShyToWaitAnimationFile,  &gEdWaveAnimationFile,         &gEdWaveAnimationFile,
    &gWEdWaveAnimationFile,       &gEdWaveAnimationFile,         &gEdFlyStartAnimationFile,
    &gYEdLookCamAnimationFile,    &gYEdLookCamAnimationFile,     &gYEdLookCamAnimationFile,
    &gEdFlyAnimationFile,         &gYEdTurnAnimationFile,        &gYEdTurnAnimationFile,
    &gYEdTurnAnimationFile,
};
