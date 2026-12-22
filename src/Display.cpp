//cpp
/* Frame-start/display-commit helpers, BG scroll shadows, 3D engine power
 * switches, and the sound-mode byte. mwccarm emits the bodies in reverse,
 * so the high sound-mode and display-bringup functions come first. */
#include "types.h"
#include "OAM.h"
#include "dGraph_c.h"
#include "nitro/gx/gx.h"
#include "nitro/gx/gx_vramcnt.h"
#include "nitro/gx/gx_load.h"
#include "nitro/gx/gx_bgcnt.h"
#include "nitro/gx/g2.h"
#include "nitro/gx/g3x.h"
#include "nitro/gx/g3imm_cmd.h"
#include "nitro/hw/registers.h"
#include "nitro/hw/mmap_global.h"
#include "nitro/mi/memory.h"

extern "C" void Sound_ChangeOutputEffect(int mode);
extern "C" void func_0203bd24(void);
extern "C" void func_0200f468(void);
extern "C" void func_0200f46c(void);
extern void func_0200f4b4(void);
extern void func_0200f4f4(void);
extern void AdvanceTransitionFader(void);
extern void AdvanceSceneFader(void);
extern void AdvanceSoftResetFader(void);
extern "C" int Are3dEnginesEnabled(void);

class dFdBrightness_c;

/* 3D engines are powered at boot. The three zero bytes after this are
   ALIGNALL(4) before the next .data input. */
u8 data_0208ee00 = 1;

u8 gSubScreenLayers;
u8 gSubScreenWindows;
u8 gMainScreenLayers;
u8 gMainScreenWindows;
u8 gSwapBuffersRequested;
short gBg0HOffset;
short gBg0VOffset;
short gSubBg2VOffset;
short gSubBg3HOffset;
short gBg2VOffset;
short gSubBg2HOffset;
short gSubBg1VOffset;
short gSubBg1HOffset;
short gSubBg3VOffset;
short gBg3HOffset;
short gBg3VOffset;
short gSubBg0HOffset;
short gSubBg0VOffset;
short gBg2HOffset;
short gBg1VOffset;
short gBg1HOffset;
dGraph_c::callback_c *gGraphCallback;
dFdBrightness_c *data_0209d4ac;
dFdBrightness_c *gTransitionFader;
union SoundModeStorage {
    u8 byte;
    u32 word;
};
union SoundModeStorage gSoundMode;

extern "C" int GetSoundMode(void) {
    return gSoundMode.byte;
}

extern "C" void SetSoundMode(int mode) {
    gSoundMode.byte = mode;
    switch (mode) {
    case 0:
        Sound_ChangeOutputEffect(1);
        break;
    case 1:
        Sound_ChangeOutputEffect(2);
        break;
    default:
        Sound_ChangeOutputEffect(0);
        break;
    }
}

void InitDisplay(void) {
    func_0203bd24();
    GX_SetPower(GX_POWER_ALL);
    GX_VBlankIntr(1);
    GX_SetBankForLCDC(GX_VRAM_LCDC_ALL);
    MI_CpuClearFast((void *)HW_LCDC_VRAM, HW_LCDC_VRAM_SIZE);
    GX_DisableBankForLCDC();
    MI_CpuFillFast((void *)HW_OAM, 0xc0, HW_OAM_SIZE);
    MI_CpuClearFast((void *)HW_PLTT, HW_PLTT_SIZE);
    gGraphCallback = 0;
    data_0209d4ac = 0;
    gTransitionFader = 0;
    func_0200f4f4();
    func_0200f46c();
}

void RunGraphCallback1(void) {
    dGraph_c::callback_c *callback = gGraphCallback;
    if (!callback)
        return;
    callback->GraphCallback1();
}

void BeginDisplayFrame(void) {
    dGraph_c::callback_c *callback = gGraphCallback;
    if (callback != 0) {
        if (callback->GraphCallback0() == 0) {
            AdvanceSoftResetFader();
            AdvanceSceneFader();
            return;
        }
    }
    OAM::Reset();
    if (Are3dEnginesEnabled() != 0) {
        func_0200f4b4();
    }
    func_0200f468();
    AdvanceSoftResetFader();
    AdvanceSceneFader();
    AdvanceTransitionFader();
}

void CommitDisplayState(void) {
    dGraph_c::callback_c *callback = gGraphCallback;
    if (callback != 0) {
        if (callback->GraphCallback2() == 0)
            return;
    }
    OAM::Flush();
    OAM::Load();
    GX_SetVisiblePlane(gMainScreenLayers);
    GXS_SetVisiblePlane(gSubScreenLayers);
    if (!(REG_DISPCNT & 8)) {
        G2_SetBG0Offset(gBg0HOffset, gBg0VOffset);
    } else {
        G3X_SetHOffset(gBg0HOffset);
    }
    G2_SetBG1Offset(gBg1HOffset, gBg1VOffset);
    G2_SetBG2Offset(gBg2HOffset, gBg2VOffset);
    G2_SetBG3Offset(gBg3HOffset, gBg3VOffset);
    REG_DISPCNT_SUB;
    G2S_SetBG0Offset(gSubBg0HOffset, gSubBg0VOffset);
    G2S_SetBG1Offset(gSubBg1HOffset, gSubBg1VOffset);
    G2S_SetBG2Offset(gSubBg2HOffset, gSubBg2VOffset);
    G2S_SetBG3Offset(gSubBg3HOffset, gSubBg3VOffset);
}

extern "C" void func_02019100(void) {
    dGraph_c::callback_c *o = gGraphCallback;
    if (o)
        o->GraphCallback3();
    gSwapBuffersRequested = 0;
}

extern "C" void Swap3dBuffers(void) {
    if (Are3dEnginesEnabled() == 0)
        return;
    G3_SwapBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_W);
    gSwapBuffersRequested = 1;
}

extern "C" void Enable3dEngines(void) {
    Swap3dBuffers();
    REG_POWCNT1 |= 8;
    REG_POWCNT1 |= 4;
    data_0208ee00 = 1;
}

extern "C" void Disable3dEngines(void) {
    Swap3dBuffers();
    REG_POWCNT1 &= ~8;
    REG_POWCNT1 &= ~4;
    data_0208ee00 = 0;
}

extern "C" int Are3dEnginesEnabled(void) {
    return data_0208ee00;
}

extern "C" void SetBg0Offset(int a, int b) {
    gBg0HOffset = a;
    gBg0VOffset = b;
}

extern "C" void SetBg1Offset(int a, int b) {
    gBg1HOffset = a;
    gBg1VOffset = b;
}

extern "C" void SetBg2Offset(int a, int b) {
    gBg2HOffset = a;
    gBg2VOffset = b;
}

extern "C" void SetBg3Offset(int a, int b) {
    gBg3HOffset = a;
    gBg3VOffset = b;
}

extern "C" void SetSubBg0Offset(int a, int b) {
    gSubBg0HOffset = a;
    gSubBg0VOffset = b;
}

extern "C" void SetSubBg1Offset(int a, int b) {
    gSubBg1HOffset = a;
    gSubBg1VOffset = b;
}

extern "C" void SetSubBg2Offset(int a, int b) {
    gSubBg2HOffset = a;
    gSubBg2VOffset = b;
}

extern "C" void SetSubBg3Offset(int a, int b) {
    gSubBg3HOffset = a;
    gSubBg3VOffset = b;
}
