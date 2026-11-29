#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV21cMgSmartball_pakkun_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN21cMgSmartball_pakkun_c12SaveSnapshotEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN21cMgSmartball_pakkun_c6UpdateEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN21cMgSmartball_pakkun_c14RestoreInitialEv[];

Lay0 _ZTV21cMgSmartball_pakkun_c = {
    &_ZN21cMgSmartball_pakkun_c12SaveSnapshotEv[0],
    &_ZN21cMgSmartball_pakkun_c6UpdateEv[0],
    &_ZN21cMgSmartball_pakkun_c14RestoreInitialEv[0],
};
