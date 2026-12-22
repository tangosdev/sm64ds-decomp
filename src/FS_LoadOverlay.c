#include "nitro/fs/overlay.h"
#include "nitro/os/system.h"
extern int FS_LoadOverlayImage(FSOverlayInfo *info);
/* Only its address is used: 0x020aa420, where the overlay region starts
 * (ov000 loads there too). */
extern void CapIconMgr_DispatchVs(void);

int FS_LoadOverlay(MIProcessor target, FSOverlayID id) {
    FSOverlayInfo info;
    unsigned int ram;
    unsigned int sum;
    if (!func_02018c00(&info, target, id) || !FS_LoadOverlayImage(&info))
        return 0;
    ram = (unsigned int)info.header.ram_address;
    if (!(ram >= (unsigned int)CapIconMgr_DispatchVs &&
          (sum = ram + info.header.ram_size, sum + info.header.bss_size <= 0x214eaa0u)))
        OS_Terminate();
    FS_StartOverlay(&info);
    return 1;
}
