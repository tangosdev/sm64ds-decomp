#include "types.h"

typedef struct {
    void *f000;
    void *f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV10dBgCh_Actr;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dBgCh_ActrD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dBgCh_ActrD0Ev[];

Lay0 _ZTV10dBgCh_Actr = {
    &_ZN10dBgCh_ActrD1Ev[0],
    &_ZN10dBgCh_ActrD0Ev[0],
};
