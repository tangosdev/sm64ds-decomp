#include "types.h"

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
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
    u32 f024;
    u32 f028;
    u32 f02c;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov018_02113b7c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov018_02113b80;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov018_02113b90;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13OnYoshiTryEatEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c13OnTurnIntoEggER7daPly_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c9Virtual50Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN15daObjIceBoard_c15OnGroundPoundedER8dActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c11OnAttacked1ERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c11OnAttacked2ERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c8OnKickedERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c8OnPushedERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c24OnHitByCannonBlastedCharERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN15daObjIceBoard_c15OnHitByMegaCharER7daPly_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c19OnHitFromUnderneathERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c16OnAimedAtWithEggEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c25OnAimedAtWithEggReturnVecEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN15daObjIceBoard_c4KillEv[];

Lay0 data_ov018_02113b7c = {
    &_ZN8dActor_c13OnYoshiTryEatEv[0],
};
Lay1 data_ov018_02113b80 = {
    &_ZN8dActor_c13OnTurnIntoEggER7daPly_c[0],
    &_ZN8dActor_c9Virtual50Ev[0],
    &_ZN15daObjIceBoard_c15OnGroundPoundedER8dActor_c[0],
    &_ZN8dActor_c11OnAttacked1ERS_[0],
};
Lay2 data_ov018_02113b90 = {
    &_ZN8dActor_c11OnAttacked2ERS_[0],
    &_ZN8dActor_c8OnKickedERS_[0],
    &_ZN8dActor_c8OnPushedERS_[0],
    &_ZN8dActor_c24OnHitByCannonBlastedCharERS_[0],
    &_ZN15daObjIceBoard_c15OnHitByMegaCharER7daPly_c[0],
    &_ZN8dActor_c19OnHitFromUnderneathERS_[0],
    &_ZN8dActor_c16OnAimedAtWithEggEv[0],
    &_ZN8dActor_c25OnAimedAtWithEggReturnVecEv[0],
    &_ZN15daObjIceBoard_c4KillEv[0],
    0x00000000,
    0x00000000,
    0x00000000,
};
