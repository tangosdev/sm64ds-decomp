/* DMA and timer one-shot callbacks, eight records. The labels inside
 * the array stay aliases of this object. */
#include "types.h"

typedef struct {
    void (*func)(void *);
    u32 enable;
    void *arg;
} OSIrqCallbackInfo;

struct OSIrqCallbackInfo OSi_IrqCallbackInfo[8];

typedef char irq_cb_extent[sizeof OSi_IrqCallbackInfo == 0x60 ? 1 : -1];
