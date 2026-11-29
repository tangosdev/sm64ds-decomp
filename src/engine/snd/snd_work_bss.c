/* Waiting-command queue, the ARM7 shared-status block and the 256
 * command records. The shared block and the array are 32-byte aligned,
 * which places them at 0x020a64e0 and 0x020a6760. data_020a7760 and
 * data_020a7f48 lie inside the array. */
#include "types.h"
#include "nitro/snd/command.h"

#define SND_PLAYER_COUNT 16
#define SND_PLAYER_VARIABLE_COUNT 16
#define SND_GLOBAL_VARIABLE_COUNT 16

typedef struct {
    s16 variable[SND_PLAYER_VARIABLE_COUNT];
    u32 tickCounter;
} SNDSharedPlayer;

typedef struct {
    u32 finishCommandTag;
    u32 playerStatus;
    u16 channelStatus;
    u16 captureStatus;
    u32 padding[5];
    SNDSharedPlayer player[SND_PLAYER_COUNT];
    s16 globalVariable[SND_GLOBAL_VARIABLE_COUNT];
} SNDSharedWork;

SNDCommand *data_020a64a8[9];
struct SNDSharedWork data_020a64e0 __attribute__((aligned(32)));
SNDCommand data_020a6760[256] __attribute__((aligned(32)));

typedef char shared_extent[sizeof data_020a64e0 == 0x280 ? 1 : -1];
typedef char commands_extent[sizeof data_020a6760 == 0x1800 ? 1 : -1];
typedef char queue_extent[sizeof data_020a64a8 == 36 ? 1 : -1];
