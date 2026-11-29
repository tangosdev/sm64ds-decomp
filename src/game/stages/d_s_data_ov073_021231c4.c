#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
    void *f018;
    u32 f01c;
    void *f020;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov073_021231c4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov008_0211153c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gEwbIceBModelFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gEwbIceBCollisionFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov008_0211155c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gEwbIceCModelFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gEwbIceCCollisionFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov008_0211159c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI13daObjEwbIce_c[];

Lay0 data_ov073_021231c4 = {
    &data_ov008_0211153c[0],   &gEwbIceBModelFile[0],
    &gEwbIceBCollisionFile[0], &data_ov008_0211155c[0],
    &gEwbIceCModelFile[0],     &gEwbIceCCollisionFile[0],
    &data_ov008_0211159c[0],   0x00000000,
    &_ZTI13daObjEwbIce_c[0],
};
