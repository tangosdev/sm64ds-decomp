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
    unsigned char padding_before_mode[0x2F2];
    u16 mode;
    unsigned char padding_before_flags[0x0A];
    WlParamFlags flags;
} WlWork;

u32 fn_023976E8(u32 enable, u32 otherAntenna) {
    if (enable > 1 || otherAntenna > 1) {
        return PARAM_RANGE;
    }
    switch (enable) {
    case 0: {
        WlWork *w = wlWork;
        w->flags.bits.otherAntenna = (u16)otherAntenna;
    } break;
    case 1: {
        WlWork *w = wlWork;
        if (w->mode != 1) {
            return 11;
        }
        w->flags.bits.otherAntenna = 0;
    } break;
    }
    {
        WlWork *w = wlWork;
        w->flags.bits.diversity = (u16)enable;
    }
    {
        WlWork *w = wlWork;
        WL_REG(0x290) = w->flags.bits.otherAntenna ^ w->flags.bits.mainAntenna;
    }
    return PARAM_OK;
}
