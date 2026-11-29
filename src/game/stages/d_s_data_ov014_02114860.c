#include "types.h"

#pragma define_section sec_data_gap3 ".data.gap3"                                                  \
                                     ".data.gap3"                                                  \
                                     ".data.gap3" far_data
#pragma section sec_data_gap3 begin

typedef struct {
    void *f000;
    void *f004;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov014_02114860;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTI20daObjWanwanShutter_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c16OnAimedAtWithEggEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c25OnAimedAtWithEggReturnVecEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS20daObjWanwanShutter_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];

Lay0 data_ov014_02114860 = {
    &_ZN8dActor_c16OnAimedAtWithEggEv[0],
    &_ZN8dActor_c25OnAimedAtWithEggReturnVecEv[0],
};
Lay1 _ZTI20daObjWanwanShutter_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS20daObjWanwanShutter_c[0],
    &_ZTI10dBgActor_c[0],
};

#pragma section sec_data_gap3 end
