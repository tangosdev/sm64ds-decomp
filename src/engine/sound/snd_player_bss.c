/* Sequence-player driver state, 0x020a4d44..0x020a552c. Definition
 * order is the size-sort permutation for these eight objects. data_020a4d84
 * is mPlayableSeqCount of sPlayer[0]. */
#include "types.h"
#include "nnsys/fnd.h"
#include "nnsys/snd/player.h"
#include "SoundPlayerRecord.h"

int data_020a4d44;
unsigned int sCaptureLock;
unsigned int sAlarmLock;
NNSFndList sPrioList;
unsigned int sChannelLock;
struct SoundPlayerRecord sPlayer[32];
NNSSndSeqPlayer sSeqPlayer[16];
NNSFndList sFreeList;

typedef char sPlayer_extent[sizeof sPlayer == 0x380 ? 1 : -1];
typedef char sSeqPlayer_extent[sizeof sSeqPlayer == 0x440 ? 1 : -1];
