#include "types.h"

/* Penguin-mother file tables at the end of ov018 .rodata. The ambiguous
 * label data_ov018_02112c08 is the second pointer of the first table.
 * const so the arrays land in .rodata, matching the cartridge section. */
struct SharedFilePtr;

extern struct SharedFilePtr gPenguinAngryTextureSequenceFile;
extern struct SharedFilePtr gPenguinWait1TextureSequenceFile;
extern struct SharedFilePtr gPenguinWait1AnimationFile;
extern struct SharedFilePtr gPenguinWalkAnimationFile;

struct SharedFilePtr *const data_ov018_02112c0c[2] = {
    &gPenguinWait1AnimationFile,
    &gPenguinWalkAnimationFile,
};

struct SharedFilePtr *const data_ov018_02112c04[2] = {
    &gPenguinAngryTextureSequenceFile,
    &gPenguinWait1TextureSequenceFile,
};

/* Unreferenced tail of ov018 .bss, from the symbol through the section end. */
unsigned int data_ov018_02113ca4[7];
