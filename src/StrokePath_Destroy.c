#include "Ov007MenuMem.h"

/* StrokePath_Destroy at 0x020c2bf8
 *
 * Matched byte-for-byte with mwccarm 1.2/sp2p3 (ov007).
 */

struct S {
    int state;        /* +0 */
    int flags;        /* +4 */
    int pad08;
    int pad0c;
    int pad10;
    int pad14;
    void *p18;        /* +0x18 */
    void *p1c;        /* +0x1c */
    void *p20;        /* +0x20 */
    void *p24;        /* +0x24 */
    void *p28;        /* +0x28 */
    void *p2c;        /* +0x2c */
};

void StrokePath_Destroy(struct S *s) {
    switch (s->state) {
    case 0:
        MenuMem_Free(s->p24);
        MenuMem_Free(s->p28);
        MenuMem_Free(s->p1c);
        break;
    case 1:
        MenuMem_Free(s->p2c);
        break;
    }
    MenuMem_Free(s->p18);
    if (s->flags & 1)
        MenuMem_Free(s->p20);
    MenuMem_Free(s);
}
