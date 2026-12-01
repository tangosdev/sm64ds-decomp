#ifndef NITRO_CARD_PULLOUT_H
#define NITRO_CARD_PULLOUT_H

/*
 * Game-card pull-out handling, under the NitroSDK's own names
 * (ntrtwl/NitroSDK nitro/card/pullOut.h, card_pullOut.c). The bodies are in
 * src/engine/card/CARD_PullOut.cpp.
 *
 * This ROM carries an older revision than ntrtwl's: it learns of the pull
 * from the card IREQ_MC interrupt, not from a PXI message, and
 * CARD_TerminateForPulledOut only tells the ARM7 and halts.
 *
 * The SDK's BOOL is spelled int: no shared header here defines BOOL.
 * The parameters are unnamed on purpose: a named parameter in a shared
 * declaration costs every including C++ file an @NNN number.
 */

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Run when the card is pulled. Nonzero: terminate now; zero: the game will. */
typedef int (*CARDPulledOutCallback)(void);

void CARD_InitPulledOutCallback(void);
void CARD_SetPulledOutCallback(CARDPulledOutCallback);
void CARD_TerminateForPulledOut(void);

#ifdef __cplusplus
}
#endif

#endif /* NITRO_CARD_PULLOUT_H */
