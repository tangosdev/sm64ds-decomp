/* Capture thread, its message queue and the ring at data_020a5718.
 * That symbol runs to sCurrent: eight 20-byte messages, then the 0x400-byte
 * stack OS_CreateThread gives the thread (top &sCurrent, size 0x400).
 * Definition order is the size-sort permutation. */
#include "types.h"
#include "nnsys/snd/fader.h"
#include "nitro/os/message.h"
#include "nitro/os/thread.h"

typedef struct {
    int running;
    int mode;
    int arg;
    int bufferCount;
    int buffer0;
    int bufferBytes;
    int block;
    int lockedChannels;
    int timerMask;
    int captureMask;
    int alarm;
    int blockCount;
    void (*callback)(int, int, int, int, int);
    int callbackArg;
    NNSSndFader fade;
    int stopAfterFade;
    int lastVolume;
} Capture;

typedef struct {
    Capture *stream;
    int size;
    int offset;
    int block;
    int address;
} CaptureMsg;

int data_020a55f8;
int data_020a55fc;
OSMessageQueue data_020a5600;
struct Capture data_020a5634;
void *data_020a5614[8];
OSThread data_020a5684;
struct {
    CaptureMsg msg[8];
    unsigned char stack[0x400];
} data_020a5718;

typedef char capture_extent[sizeof data_020a5634 == 0x50 ? 1 : -1];
typedef char capture_queue_extent[sizeof data_020a5600 == 0x14 ? 1 : -1];
typedef char capture_msgs_extent[sizeof data_020a5718 == 0x4a0 ? 1 : -1];
typedef char capture_thread_extent[sizeof data_020a5684 == 0x94 ? 1 : -1];
