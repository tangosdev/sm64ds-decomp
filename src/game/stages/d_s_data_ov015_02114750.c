#include "types.h"

#pragma define_section sec_data_gap4 ".data_gap4"                                                  \
                                     ".data_gap4"                                                  \
                                     ".data_gap4" far_data
#pragma section sec_data_gap4 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov015_02114750;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c13OnHeapCreatedEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17daObjBk_Rotebar_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17daObjBk_Rotebar_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13OnYoshiTryEatEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13OnTurnIntoEggER7daPly_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c9Virtual50Ev[];

Lay0 data_ov015_02114750 = {
    &_ZN7fBase_c13OnHeapCreatedEv[0],
    &_ZN17daObjBk_Rotebar_cD1Ev[0],
    &_ZN17daObjBk_Rotebar_cD0Ev[0],
    &_ZN8dActor_c13OnYoshiTryEatEv[0],
    &_ZN8dActor_c13OnTurnIntoEggER7daPly_c[0],
    &_ZN8dActor_c9Virtual50Ev[0],
};

#pragma section sec_data_gap4 end
