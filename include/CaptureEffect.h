#ifndef CAPTUREEFFECT_H
#define CAPTUREEFFECT_H

/* The sound-capture effect at gCaptureEffect. NNS_SndCaptureStartOutputEffect starts the
 * capture with EffectCallback as its callback and &gCaptureEffect as the
 * callback's argument; NNS_SndCaptureChangeOutputEffect switches the kind. On each captured
 * buffer EffectCallback runs the optional user callback, then the built-in
 * effect for kind: 0 none, 1 the stereo widener SurroundProc, 2 the
 * cross-echo HeadphoneProc. Both effects keep their state in work, which
 * is cleared (0xc0 bytes) whenever the kind changes. Plain C types: some
 * users do not include types.h. */

/* The capture callback's shape: left and right buffers, length in bytes,
 * format, then the argument. */
typedef void (*CaptureEffectCallback)(void *, void *, unsigned int, int, int);

/* One entry of the cross-echo's delay line. */
typedef struct EchoChan {
    int l; /* 0x0 */
    int r; /* 0x4 */
} EchoChan;

typedef union CaptureEffectWork {
    int history[2];    /* kind 1: the previous buffer's last two L-R differences */
    EchoChan echo[24]; /* kind 2: the 24-sample delay line */
} CaptureEffectWork;

typedef char CaptureEffectWork_size_must_be_0xc0[sizeof(CaptureEffectWork) == 0xc0 ? 1 : -1];

typedef struct CaptureEffect {
    int kind;                 /* 0x00 -- 0 none, 1 SurroundProc, 2 HeadphoneProc */
    CaptureEffectCallback fn; /* 0x04 -- the user callback, run first when set */
    int arg;                  /* 0x08 -- its last argument */
    CaptureEffectWork work;   /* 0x0c */
} CaptureEffect;

typedef char CaptureEffect_size_must_be_0xcc[sizeof(CaptureEffect) == 0xcc ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif
extern CaptureEffect gCaptureEffect;

void EffectCallback(short *, short *, unsigned int, int, CaptureEffect *);
void SurroundProc(short *, short *, unsigned int, CaptureEffect *);
void HeadphoneProc(short *, short *, unsigned int, CaptureEffect *);
#ifdef __cplusplus
}
#endif

#endif
