#include "types.h"
#include "nitro/spi/tp.h"

extern volatile TPData data_020a0df8[];
extern TPData data_020a0dd8;

/* Read the touch panel through the auto-sampling ring InitTouchPanel starts
   (data_020a0df8, nine samples, four samples a frame). Of the four samples
   before the latest index (TP_GetLatestIndexInAuto), an invalid one counts
   as untouched. The newest run of three touched samples has its middle one
   calibrated into data_020a0dd8 (TP_GetCalibratedPoint); with no touch at
   all it becomes a release at (0xff, 0xff), and anything in between keeps
   the last point.
   UpdateLinkInput copies the result into the local input record. */
void ReadTouchPanel(TPData *out) {
    TPData samples[4];
    int i;
    int flag;
    int idx;

    idx = TP_GetLatestIndexInAuto();
    flag = 0;
    for (i = 0; i < 4; i++) {
        int k = idx - 4 + i;
        if (k < 0)
            k += 9;
        if (data_020a0df8[k].touch != 0)
            flag = 1;
        if (data_020a0df8[k].validity != 0) {
            samples[i].touch = 0;
        } else {
            samples[i].x = data_020a0df8[k].x;
            samples[i].y = data_020a0df8[k].y;
            samples[i].touch = data_020a0df8[k].touch;
            samples[i].validity = data_020a0df8[k].validity;
        }
    }

    if (samples[3].touch != 0 && samples[2].touch != 0 && samples[1].touch != 0) {
        TP_GetCalibratedPoint(&data_020a0dd8, &samples[2]);
    } else if (samples[0].touch != 0 && samples[1].touch != 0 && samples[2].touch != 0) {
        TP_GetCalibratedPoint(&data_020a0dd8, &samples[1]);
    } else if (flag == 0) {
        data_020a0dd8.touch = 0;
        data_020a0dd8.x = 0xff;
        data_020a0dd8.y = 0xff;
        data_020a0dd8.validity = 0;
    }

    *out = data_020a0dd8;
}
