#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    u32 f00c;
    void *f010;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV19cMgSmartball_ball_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN19cMgSmartball_ball_c12SaveSnapshotEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN19cMgSmartball_ball_c6UpdateEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN19cMgSmartball_ball_c14RestoreInitialEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI20cMgSmartball_dokan_c[];

Lay0 _ZTV19cMgSmartball_ball_c = {
    &_ZN19cMgSmartball_ball_c12SaveSnapshotEv[0],
    &_ZN19cMgSmartball_ball_c6UpdateEv[0],
    &_ZN19cMgSmartball_ball_c14RestoreInitialEv[0],
    0x00000000,
    &_ZTI20cMgSmartball_dokan_c[0],
};
