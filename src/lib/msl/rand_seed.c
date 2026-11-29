/* rand's seed. Four bytes, so it cannot follow the 8-byte hex-float
 * spelling in the same .data contribution. */
#include "types.h"

unsigned int random_next = 1;
