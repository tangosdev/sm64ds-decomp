#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov014_021145c4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gBAnaShutterModelFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gBAnaShutterCollisionFile[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov014_02114578[];

Lay0 data_ov014_021145c4 = {
    &gBAnaShutterModelFile[0],
    &gBAnaShutterCollisionFile[0],
    &data_ov014_02114578[0],
};
