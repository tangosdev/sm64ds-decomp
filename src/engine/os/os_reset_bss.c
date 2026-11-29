/* Reset handshake flags and the geometry-command DMA parameter
 * block. The DMA block is defined between the two halfwords so the size
 * sort emits the halfwords first and the 32-byte block at 0x020a6460. */
#include "types.h"

typedef struct {
    int isBusy;
    u32 dmaNo;
    u32 src;
    u32 length;
    void (*callback)(void *);
    void *arg;
    u32 fifoCond;
    void (*fifoFunc)(void);
} MIiGXDmaParams;

u16 OSi_IsInitReset;
struct MIiGXDmaParams MIi_GXDmaParams;
volatile u16 OSi_IsResetOccurred;

typedef char gx_dma_extent[sizeof MIi_GXDmaParams == 32 ? 1 : -1];
