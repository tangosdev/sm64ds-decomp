#include "Ov007MenuMem.h"

/* BgList_Destroy @ 0x20c05f8 (ov007) -- tail-call veneer to MenuMem_Free
 * (0x20c3d1c).
 * ldr ip, [pc]; bx ip; .word 0x20c3d1c
 */

void BgList_Destroy(void *p) {
    MenuMem_Free(p);
}
