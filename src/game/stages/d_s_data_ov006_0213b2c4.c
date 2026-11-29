#include "types.h"

#pragma define_section sec_data_gap50 ".data.gap50"                                                \
                                      ".data.gap50"                                                \
                                      ".data.gap50" far_data
#pragma section sec_data_gap50 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    u32 f014;
    void *f018;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV18dMgTrmpln3DMario_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN18dMgTrmpln3DMario_c6GetPosEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN18dMgTrmpln3DMario_c10GetPrevPosEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN18dMgTrmpln3DMario_c11GetVelocityEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN18dMgTrmpln3DMario_c8IsActiveEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN19dMgTrmpObjAdapter_c5ClearEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI17dMgTrmpln2Mario_c[];

Lay0 _ZTV18dMgTrmpln3DMario_c = {
    &_ZN18dMgTrmpln3DMario_c6GetPosEv[0],
    &_ZN18dMgTrmpln3DMario_c10GetPrevPosEv[0],
    &_ZN18dMgTrmpln3DMario_c11GetVelocityEv[0],
    &_ZN18dMgTrmpln3DMario_c8IsActiveEv[0],
    &_ZN19dMgTrmpObjAdapter_c5ClearEv[0],
    0x00000000,
    &_ZTI17dMgTrmpln2Mario_c[0],
};

#pragma section sec_data_gap50 end
