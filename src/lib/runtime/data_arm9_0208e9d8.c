#include "types.h"

typedef struct {
    void *f000;
    void *f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 VTable_dExtFrameCtrl_c_dExtAnm2Model_cThunk;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZThn80_N15dExtAnm2Model_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZThn80_N15dExtAnm2Model_cD0Ev[];

Lay0 VTable_dExtFrameCtrl_c_dExtAnm2Model_cThunk = {
    &_ZThn80_N15dExtAnm2Model_cD1Ev[0],
    &_ZThn80_N15dExtAnm2Model_cD0Ev[0],
};
