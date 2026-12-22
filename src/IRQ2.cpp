//cpp
/* IRQ VBlank setup and the two VBlank waits. InitVBlankHandler arms the
 * handler; VBlankHandler counts frames and wakes the two thread queues;
 * WaitForVBlank and WaitForFrame are the threads' side, sleeping on them.
 *
 * - data_0209d4fc is woken on every VBlank: WaitForVBlank sleeps on it.
 * - data_0209d500 is woken every gFrameStep VBlanks while data_0209d4f0
 *   is up: WaitForFrame, the main loop's frame wait, sleeps on it.
 *
 * Edges: the two queues are referenced by these four functions and nothing
 * else in arm9. func_0201a490 before the run calls a hook on another
 * object; InstallSceneOverlayHooks after it installs the scene's actor create hooks.
 *
 * leftovers:
 * - Deferred codegen emits .text backwards, so the file is written highest
 *   address first and comes out in ROM order. Do not reorder.
 * - The queues are OSThreadQueue halfwords (nitro/os/thread.h); a word type
 *   turns the setup stores into str.
 * - The globals keep their linker names. Nothing in this file recovers one.
 */

#include "types.h"
#include "nitro/os/interrupt.h"
#include "nitro/os/interrupt_check.h"
#include "nitro/os/thread.h"

extern "C" {
extern int data_0209d514;
extern int gFrameStep;
extern u8 data_0209d4f0;
extern u16 data_0209d500;
extern u16 data_0209d4fc;
extern void func_02019100(void);
extern u8 data_0209d4dc;
}
extern void CommitDisplayState(void);

// 0x0201a534 (0x98)
namespace IRQ {

void VBlankHandler(void) {
    u16 *waiter;
    data_0209d514 = data_0209d514 + 1;
    if ((data_0209d514 >= gFrameStep) && (data_0209d4f0 != 0)) {
        OS_WakeupThread(&data_0209d500);
        data_0209d514 = 0;
        CommitDisplayState();
    }
    waiter = &data_0209d4fc;
    OS_WakeupThread(waiter);
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
    func_02019100();
}
}

// 0x0201a4e4 (0x50)
void InitVBlankHandler(void) {
    data_0209d4fc = 0;
    data_0209d500 = 0;
    OS_SetIrqFunction(OS_IE_V_BLANK, IRQ::VBlankHandler);
    data_0209d4dc = 1;
}

// 0x0201a4d0 (0x14)
/* Sleep until the next VBlank. */
extern "C" void WaitForVBlank(void) {
    OS_SleepThread(&data_0209d4fc);
}

// 0x0201a4bc (0x14)
/* The main loops' frame wait (func_020197b8 and func_020199a4 raise
 * data_0209d4f0 around it). */
extern "C" void WaitForFrame(void) {
    OS_SleepThread(&data_0209d500);
}
