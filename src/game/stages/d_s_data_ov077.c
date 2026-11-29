#include "types.h"

/* Lakitu (Jugem) state handlers. Same eight-byte {function, 0} shape as
 * the other late-overlay state slots: a member-pointer global would be
 * .bss, and these addresses are initialized .data. */
typedef struct {
    void (*fn)(void);
    int adj;
} RawPmf;

void _ZN7daJgm_c15EnterHoverStateEv(void);
void _ZN7daJgm_c16UpdateThrowStateEv(void);
void _ZN7daJgm_c14EnterSpitStateEv(void);
void _ZN7daJgm_c15UpdateFallStateEv(void);
void _ZN7daJgm_c21UpdateYoshiMouthStateEv(void);
void _ZN7daJgm_c15UpdateSpitStateEv(void);
void _ZN7daJgm_c14EnterFallStateEv(void);
void _ZN7daJgm_c20EnterYoshiMouthStateEv(void);
void _ZN7daJgm_c15EnterThrowStateEv(void);
void _ZN7daJgm_c16UpdateHoverStateEv(void);

struct RawPmf data_ov077_02127820 = {_ZN7daJgm_c15EnterThrowStateEv, 0};
struct RawPmf data_ov077_02127818 = {_ZN7daJgm_c20EnterYoshiMouthStateEv, 0};
struct RawPmf data_ov077_02127810 = {_ZN7daJgm_c14EnterFallStateEv, 0};
struct RawPmf data_ov077_02127808 = {_ZN7daJgm_c15UpdateSpitStateEv, 0};
struct RawPmf data_ov077_02127800 = {_ZN7daJgm_c21UpdateYoshiMouthStateEv, 0};
struct RawPmf data_ov077_021277f8 = {_ZN7daJgm_c15UpdateFallStateEv, 0};
struct RawPmf data_ov077_021277f0 = {_ZN7daJgm_c14EnterSpitStateEv, 0};
struct RawPmf data_ov077_021277e8 = {_ZN7daJgm_c16UpdateThrowStateEv, 0};
struct RawPmf data_ov077_021277e0 = {_ZN7daJgm_c15EnterHoverStateEv, 0};
struct RawPmf data_ov077_02127828 = {_ZN7daJgm_c16UpdateHoverStateEv, 0};
