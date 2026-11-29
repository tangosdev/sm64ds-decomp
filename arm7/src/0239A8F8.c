typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

#define WL_REG(offset) (*(vu16 *)(0x04808000 + (offset)))
#define wlWorkPlain (*(WlWork **)0x0380FFF4)

typedef struct WlCam {
    u16 numSta;
    u16 powerMgtMap;
    u16 activeMap;
    u16 notAssocMap;
} WlCam;

typedef struct WlWork {
    unsigned char padding[0x4E8];
    WlCam cam;
} WlWork;

void fn_0239A8F8(u16 index, u16 mode) {
    u32 awake;
    wlWorkPlain->cam.powerMgtMap = (wlWorkPlain->cam.powerMgtMap & ~(1U << index)) | (mode << index);
    awake = wlWorkPlain->cam.notAssocMap;
    if (wlWorkPlain->cam.powerMgtMap & ~awake) {
        WL_REG(0x0AC) = 8;
    } else {
        WL_REG(0x0AE) = 8;
    }
}
