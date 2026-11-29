/* gSPLRandomState and the NitroSystem root-heap list. The two 4-byte
 * objects have to be defined with the list between them: that is the
 * permutation whose .bss size sort lands in address order.
 * PARTICLE_RNG_STATE was a second symbols.txt name for this same word.
 * A complete claim replaces the gap object that used to export both, and
 * this compiler will not give one BSS object two names. */
#include "types.h"
#include "nnsys/fnd.h"

u32 gSPLRandomState;
NNSFndList sRootList;
int sRootListInitialized;
