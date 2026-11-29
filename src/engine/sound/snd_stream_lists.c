/* Stream free list, the 16 stream buffer addresses, and the 16
 * per-channel stream words. Unique sizes, already in address order. */
#include "types.h"
#include "nnsys/fnd.h"

typedef struct {
    int buffer;
    int volume;
} StreamChan;

NNSFndList data_020a552c;
int data_020a5538[16];
struct StreamChan data_020a5578[16];

typedef char stream_list_extent[sizeof data_020a552c == 0xc ? 1 : -1];
typedef char stream_buf_extent[sizeof data_020a5538 == 0x40 ? 1 : -1];
typedef char stream_chan_extent[sizeof data_020a5578 == 0x80 ? 1 : -1];
