#include "Ov007Work.h"

extern void Display_UploadOam(struct Ov007Display *d);
extern void Display_UploadBg(struct Ov007Display *d);

/* The display hook func_ov007_020b6eb4 calls: Display_UploadOam loads the
 * display record's two OAM buffers and Display_UploadBg uploads its main
 * and sub BG layer lists. */
void Display_Upload(void) {
    Display_UploadOam(gMenuWork->display);
    Display_UploadBg(gMenuWork->display);
}
