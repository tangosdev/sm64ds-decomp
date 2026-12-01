//cpp
/* Game-card pull-out detection (SDK card module), .text 0x020610ac..0x0206116c.
 * The card slot raises IE bit 20 (IREQ_MC) when the card is pulled. The
 * handler records the event, asks the game's callback whether to carry on,
 * and otherwise tells the ARM7 over PXI and stops.
 *
 * mwccarm emits .text in reverse source order, so the file reads from the
 * top of the run down: init, set callback, terminate, IRQ handler.
 *
 * leftovers: the pulled-out flag and the callback word (data_020a89a0,
 * data_020a89a4) keep their address names.
 */
#include "nitro/os/system.h"
#include "nitro/os/interrupt.h"
#include "nitro/pxi/fifo.h"
#include "nitro/card/card_pullOut.h"

#define FALSE 0

namespace IRQ {

void GameCardIREQMCHandler(void);

}

extern "C" {
extern u8 data_020a89a0[];         /* set once the card has been pulled */
extern CARDPulledOutCallback data_020a89a4; /* nonzero return: terminate */
}

extern "C" {

// Install the pull-out handler on the card interrupt.
void CARD_InitPulledOutCallback(void) {
    OSIntrMode saved = OS_DisableInterrupts();
    OS_SetIrqFunction(OS_IE_CARD_IREQ, IRQ::GameCardIREQMCHandler);
    OS_EnableIrqMask(OS_IE_CARD_IREQ);
    OS_RestoreInterrupts(saved);
}

// Register the game's pull-out callback.
void CARD_SetPulledOutCallback(CARDPulledOutCallback callback) {
    data_020a89a4 = callback;
}

// Tell the ARM7 the card is gone, then stop for good.
void CARD_TerminateForPulledOut(void) {
    while (PXI_SendWordByFifo(PXI_FIFO_TAG_CTRDG, 2, FALSE) != PXI_FIFO_SUCCESS)
        ;
    for (;;)
        ;
}
}

namespace IRQ {

// The card interrupt: flag it, then terminate unless the callback says no.
void GameCardIREQMCHandler() {
    CARDPulledOutCallback callback = data_020a89a4;
    int result = 1;
    *(int *)data_020a89a0 = result;
    if (callback)
        result = callback();
    if (result == 0)
        return;
    CARD_TerminateForPulledOut();
}

}

/* The pulled-out flag and the game callback word after it. One object;
   data_020a89a4 is an interior label. */
u8 data_020a89a0[8];
