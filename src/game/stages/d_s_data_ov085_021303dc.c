#include "types.h"

typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    void *f020;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_KANBAN;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z23daObjKanban_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI13daObjKanban_c[];

Lay0 g_profile_KANBAN = {
    &_Z23daObjKanban_c_classInitv[0],
    0x00a600b7,
    0x00000002,
    0x00060000,
    0x00300000,
    0x01000000,
    0x00000000,
    0x00000000,
    &_ZTI13daObjKanban_c[0],
};
