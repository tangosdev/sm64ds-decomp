/* Eight ARM9 alarm callbacks. */
#include "types.h"

typedef struct {
    void (*cb)(void *);
    void *data;
    u8 id;
    u8 padding[3];
} AlarmCallback;

struct AlarmCallback data_020a7f60[8];

typedef char alarm_cb_extent[sizeof data_020a7f60 == 0x60 ? 1 : -1];
