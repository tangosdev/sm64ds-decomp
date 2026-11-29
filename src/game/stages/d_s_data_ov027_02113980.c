#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov027_02113980;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c9Virtual50Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c15OnGroundPoundedERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c11OnAttacked1ERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c11OnAttacked2ERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c8OnKickedERS_[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c8OnPushedERS_[];

Lay0 data_ov027_02113980 = {
    &_ZN8dActor_c9Virtual50Ev[0],      &_ZN8dActor_c15OnGroundPoundedERS_[0],
    &_ZN8dActor_c11OnAttacked1ERS_[0], &_ZN8dActor_c11OnAttacked2ERS_[0],
    &_ZN8dActor_c8OnKickedERS_[0],     &_ZN8dActor_c8OnPushedERS_[0],
};
