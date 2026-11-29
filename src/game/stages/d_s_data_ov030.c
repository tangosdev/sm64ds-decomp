#include "types.h"

struct SharedFilePtr;

extern struct SharedFilePtr gMonkeyHoldAnimationFile;
extern struct SharedFilePtr gMonkeyJumpStAnimationFile;
extern struct SharedFilePtr gMonkeyJumpEdAnimationFile;
extern struct SharedFilePtr gMonkeyRunStAnimationFile;
extern struct SharedFilePtr gMonkeyRunAnimationFile;
extern struct SharedFilePtr gMonkeyRunEdAnimationFile;
extern struct SharedFilePtr data_ov030_02115cf0;
extern struct SharedFilePtr gMonkeyWait2AnimationFile;
extern struct SharedFilePtr gMonkeyWait3AnimationFile;
extern struct SharedFilePtr gMonkeyWait4AnimationFile;
extern char _ZTI7daMky_c[];

/* Ten animation handles, cartridge order. Pointers are const so this is .rodata. */
struct SharedFilePtr *const data_ov030_02114824[10] = {
    &gMonkeyHoldAnimationFile,  &gMonkeyJumpStAnimationFile, &gMonkeyJumpEdAnimationFile,
    &gMonkeyRunStAnimationFile, &gMonkeyRunAnimationFile,    &gMonkeyRunEdAnimationFile,
    &data_ov030_02115cf0,       &gMonkeyWait2AnimationFile,  &gMonkeyWait3AnimationFile,
    &gMonkeyWait4AnimationFile,
};

/* Indexed as void ** rows, then a null and the class typeinfo. The vtable
 * starts at the next symbol and is not covered. */
void **data_ov030_02115bc8[13] = {
    (void **)&data_ov030_02115cf0,
    (void **)&gMonkeyWait4AnimationFile,
    (void **)&data_ov030_02115cf0,
    (void **)&gMonkeyWait2AnimationFile,
    (void **)&gMonkeyWait2AnimationFile,
    (void **)&gMonkeyWait2AnimationFile,
    (void **)&gMonkeyWait2AnimationFile,
    (void **)&gMonkeyWait3AnimationFile,
    (void **)&gMonkeyWait4AnimationFile,
    (void **)&gMonkeyWait3AnimationFile,
    (void **)&gMonkeyWait4AnimationFile,
    0,
    (void **)&_ZTI7daMky_c,
};
