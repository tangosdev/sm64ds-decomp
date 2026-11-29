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
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV17dMgTrmpln2Mario_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dMgTrmpln2Mario_c6GetPosEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dMgTrmpln2Mario_c10GetPrevPosEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dMgTrmpln2Mario_c11GetVelocityEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dMgTrmpln2Mario_c8IsActiveEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN23dMgTrmpRingObjAdapter_c5ClearEv[];

Lay0 _ZTV17dMgTrmpln2Mario_c = {
    &_ZN17dMgTrmpln2Mario_c6GetPosEv[0],       &_ZN17dMgTrmpln2Mario_c10GetPrevPosEv[0],
    &_ZN17dMgTrmpln2Mario_c11GetVelocityEv[0], &_ZN17dMgTrmpln2Mario_c8IsActiveEv[0],
    &_ZN23dMgTrmpRingObjAdapter_c5ClearEv[0],
};

#pragma section sec_data_gap50 end
