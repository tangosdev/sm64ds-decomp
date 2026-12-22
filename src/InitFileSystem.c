#include "nitro/fs/file.h"

extern void ClearLoadedOverlays(void);

/* Bring up the file system at boot (InitGame): FS_Init is
   NitroSDK's FS_Init (once only, guarded by its is_init), here with DMA
   channel 2, then every loaded-overlay slot is freed. */
void InitFileSystem(void) {
    FS_Init(2);
    ClearLoadedOverlays();
}
