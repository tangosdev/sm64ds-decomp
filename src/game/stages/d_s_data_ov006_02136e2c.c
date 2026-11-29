#include "types.h"

#pragma define_section sec_data_gap23 ".data.gap23"                                                \
                                      ".data.gap23"                                                \
                                      ".data.gap23" far_data
#pragma section sec_data_gap23 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sPanelBannerSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02136e30;

Lay0 sPanelBannerSprites = {
    &data_ov006_02136e30,
};
Lay1 data_ov006_02136e30 = {{
    0x41f800f8,
    0xffff0088,
}};

#pragma section sec_data_gap23 end
