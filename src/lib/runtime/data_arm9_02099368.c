#include "types.h"

typedef struct {
    void *f000;
    void *f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV5dBgPi;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN5dBgPiD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN5dBgPiD0Ev[];

Lay0 _ZTV5dBgPi = {
    &_ZN5dBgPiD1Ev[0],
    &_ZN5dBgPiD0Ev[0],
};
