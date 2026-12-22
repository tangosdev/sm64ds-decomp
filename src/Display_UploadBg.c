#include "Ov007Display.h"

extern void BgList_Upload(Ov007BgList *list);

/* Applies the main and sub BG layer lists (BgList_Upload). */
void Display_UploadBg(Ov007Display *d) {
    BgList_Upload(d->bgListMain);
    BgList_Upload(d->bgListSub);
}
