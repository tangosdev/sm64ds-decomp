/* Open sound archive, the player-heap list, the free command list
 * and the four streams (stride 0x12c, SoundEngine.cpp's Obj_205212c).
 * Definition order puts the stream block ahead of the second list so the
 * two 12-byte lists link in address order. */
#include "types.h"
#include "nnsys/fnd.h"

void *sCurrent;
NNSFndList sFreeCommandList;
unsigned char data_020a5bd4[4][0x12c];
NNSFndList data_020a5bc8;

typedef char streams_extent[sizeof data_020a5bd4 == 0x4b0 ? 1 : -1];
