#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    void *f014;
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
    void *f018;
    void *f01c;
    void *f020;
    void *f024;
    void *f028;
    void *f02c;
    void *f030;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI10dBgW_KcMbg;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS10dBgW_KcMbg;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTV10dBgW_KcMbg;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI7dBgW_Kc[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dBgW_KcMbgD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dBgW_KcMbgD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dBgW_KcMbg9Virtual08Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7dBgW_Kc14GetSurfaceInfoEsR11SurfaceInfo[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dBgW_KcMbg9GetNormalEsR7Vector3[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dBgW_KcMbg17GetTriangleOriginEsR7Vector3[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dBgW_KcMbg10DetectClsnER9dBgCh_Gnd[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dBgW_KcMbg10DetectClsnER9dBgCh_Lin[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dBgW_KcMbg10DetectClsnER12dBgCh_SphCrr[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN4dBgW10BeforeClsnER5dBgPiP8dActor_cR7Vector3P10Vector3_16S7_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dBgW_KcMbg12TransformPosERK7Vector3RS0_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dBgW_KcMbg14GetAngularVelYEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dBgW_KcMbg11GetVelocityER7Vector3[];

Lay0 _ZTI10dBgW_KcMbg = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS10dBgW_KcMbg,
    &_ZTI7dBgW_Kc[0],
};
Lay1 _ZTS10dBgW_KcMbg = {
    0x42643031, 0x4b5f5767, 0x67624d63, 0x00000000, 0x00000000, &_ZTI10dBgW_KcMbg,
};
Lay2 _ZTV10dBgW_KcMbg = {
    &_ZN10dBgW_KcMbgD1Ev[0],
    &_ZN10dBgW_KcMbgD0Ev[0],
    &_ZN10dBgW_KcMbg9Virtual08Ev[0],
    &_ZN7dBgW_Kc14GetSurfaceInfoEsR11SurfaceInfo[0],
    &_ZN10dBgW_KcMbg9GetNormalEsR7Vector3[0],
    &_ZN10dBgW_KcMbg17GetTriangleOriginEsR7Vector3[0],
    &_ZN10dBgW_KcMbg10DetectClsnER9dBgCh_Gnd[0],
    &_ZN10dBgW_KcMbg10DetectClsnER9dBgCh_Lin[0],
    &_ZN10dBgW_KcMbg10DetectClsnER12dBgCh_SphCrr[0],
    &_ZN4dBgW10BeforeClsnER5dBgPiP8dActor_cR7Vector3P10Vector3_16S7_[0],
    &_ZN10dBgW_KcMbg12TransformPosERK7Vector3RS0_[0],
    &_ZN10dBgW_KcMbg14GetAngularVelYEv[0],
    &_ZN10dBgW_KcMbg11GetVelocityER7Vector3[0],
};
