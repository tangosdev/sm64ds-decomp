#include "types.h"
#include "Ov007Light.h"
#include "Ov007MenuMem.h"

const VecFx32 data_ov007_020d7dac = {0, 0, 0x1000};
extern void Light_UpdateDirection(Ov007Light *light);

/* Builds hardware light `id`: white, enabled, shining from
 * data_ov007_020d7dac towards the origin. */
Ov007Light *Light_Create(int id) {
    Ov007Light *light = func_ov007_020c3df4(0, sizeof(Ov007Light));
    light->id = id;
    light->source = data_ov007_020d7dac;
    {
        VecFx32 zero = {0, 0, 0};
        light->target = zero;
    }
    light->color = 0x7fff;
    light->enabled = 1;
    Light_UpdateDirection(light);
    return light;
}
