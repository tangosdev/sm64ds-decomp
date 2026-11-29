#include "types.h"

/* Ewb-ice state handlers. A C++ member pointer is a dynamic initializer:
 * mwcc puts the global in .bss and the bytes in an unnamed .data temp.
 * These ROM slots are named .data relocations, an ordinary function
 * pointer plus a zero this-adjustment, eight bytes each. */
typedef struct {
    void (*fn)(void);
    int adj;
} RawPmf;

void _ZN13daObjEwbIce_c16StateSink_UpdateEv(void);
void _ZN13daObjEwbIce_c16StateArena_EnterEv(void);
void _ZN13daObjEwbIce_c15StateSink_EnterEv(void);
void _ZN13daObjEwbIce_c17StateArena_UpdateEv(void);
void _ZN13daObjEwbIce_c18StateReport_UpdateEv(void);
void _ZN13daObjEwbIce_c17StateReport_EnterEv(void);
void _ZN13daObjEwbIce_c19StateSettled_UpdateEv(void);
void _ZN13daObjEwbIce_c18StateSettled_EnterEv(void);

struct RawPmf data_ov073_0212313c = {_ZN13daObjEwbIce_c19StateSettled_UpdateEv, 0};
struct RawPmf data_ov073_02123134 = {_ZN13daObjEwbIce_c17StateReport_EnterEv, 0};
struct RawPmf data_ov073_0212312c = {_ZN13daObjEwbIce_c18StateReport_UpdateEv, 0};
struct RawPmf data_ov073_02123124 = {_ZN13daObjEwbIce_c17StateArena_UpdateEv, 0};
struct RawPmf data_ov073_0212311c = {_ZN13daObjEwbIce_c15StateSink_EnterEv, 0};
struct RawPmf data_ov073_02123114 = {_ZN13daObjEwbIce_c16StateArena_EnterEv, 0};
struct RawPmf data_ov073_0212310c = {_ZN13daObjEwbIce_c16StateSink_UpdateEv, 0};
struct RawPmf data_ov073_02123144 = {_ZN13daObjEwbIce_c18StateSettled_EnterEv, 0};
