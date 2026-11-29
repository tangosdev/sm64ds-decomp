#include "types.h"

typedef struct {
    void *f000;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZSt8thandler;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZSt9dthandlerv[];

Lay0 _ZSt8thandler = {
    &_ZSt9dthandlerv[0],
};
