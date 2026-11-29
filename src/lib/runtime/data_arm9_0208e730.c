#include "types.h"

typedef struct {
    void *f000;
    void *f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV8dClipper;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dClipperD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dClipperD0Ev[];

Lay0 _ZTV8dClipper = {
    &_ZN8dClipperD1Ev[0],
    &_ZN8dClipperD0Ev[0],
};
