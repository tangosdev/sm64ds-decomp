typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

#define PARAM_OK 0
#define PARAM_RANGE 5

#define WL_REG(offset) (*(vu16 *)(0x04808000 + (offset)))
#define wlWork (*(WlWork *volatile *)0x0380FFF4)

typedef union WlParamFlags {
    u16 raw;
    struct {
        u16 beaconType : 1;
        u16 bcSsidResponse : 1;
        u16 preambleType : 1;
        u16 mainAntenna : 1;
        u16 diversity : 1;
        u16 otherAntenna : 1;
        u16 beaconIndicate : 1;
        u16 nullKeyMode : 1;
        u16 unused : 8;
    } bits;
} WlParamFlags;

typedef struct WlWork {
    unsigned char padding[0x2FE];
    WlParamFlags flags;
} WlWork;

u32 fn_023977CC(u32 antenna) {
    if (antenna > 1) {
        return PARAM_RANGE;
    }
    {
        WlWork *w = wlWork;
        w->flags.bits.mainAntenna = (u16)antenna;
    }
    {
        WlWork *w = wlWork;
        WL_REG(0x290) = w->flags.bits.otherAntenna ^ w->flags.bits.mainAntenna;
    }
    return PARAM_OK;
}
