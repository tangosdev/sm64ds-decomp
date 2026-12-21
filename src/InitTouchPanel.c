#include "nitro/spi/tp.h"
#include "nitro/os/system.h"

extern TPCalibrateParam data_020a0de0;
extern volatile TPData data_020a0df8[9];

/* Touch-panel setup at boot (func_0201a054): TP_Init, TP_GetUserInfo and
   TP_SetCalibrateParam on the calibration data_020a0de0, then the SDK's
   synchronous TP_RequestSetStability(3, 30) and TP_RequestAutoSamplingStart
   at V-count 0, four samples a frame, into the nine-entry ring
   data_020a0df8 that ReadTouchPanel reads. An error from either crashes. */
void InitTouchPanel(void)
{
    TP_Init();
    TP_GetUserInfo(&data_020a0de0);
    TP_SetCalibrateParam(&data_020a0de0);
    if (TP_RequestSetStability(3, 30) != 0)
        OS_Terminate();
    if (TP_RequestAutoSamplingStart(0, 4, (TPData *)data_020a0df8, 9) != 0)
        OS_Terminate();
}

/* The nine-entry auto-sampling ring ReadTouchPanel reads: nine TPData,
   0x48 bytes. The words the ROM keeps right after it (0x020a0e40 on) are
   the player-slot, pad and heap data of other translation units. */
volatile TPData data_020a0df8[9];
