//cpp
#include "types.h"
#include "Heap.h"
#include "Memory.h"
#include "nitro/os/init.h"

extern "C" {

/* local extern: no header declares these two game functions yet
   (src/PutStartupNewlines.c, src/unnamed/arm9/0201/func_02019dfc.cpp). */
extern void PutStartupNewlines(void);
extern void RegisterCardPulledOutCallback(void);

/* NitroSDK's startup hook. crt0 calls it after _fp_init and before
 * __call_static_initializers (_start, src/_start.c). The SDK's own copy is
 * empty, and a game supplies its own. This one runs OS_Init, prints two
 * blank lines to the debug output (silent on a retail cartridge), registers
 * the card pull-out callback, and builds the root heap, so the heap exists
 * before any static constructor runs. */
void NitroStartUp(void) {
    OS_Init();
    PutStartupNewlines();
    RegisterCardPulledOutCallback();
    mHeap::Heap_t::InitializeRootHeap();
    Memory::rootHeapPtr->SetNodeID(1);
}
}
