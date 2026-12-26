/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MpLabel MpLabel;
struct MpLabel {
    char _p0[0x5C];
    s32 color_override;
};

s32 mp_widget_init();

/* Initializes the base widget and clears the color override at +0x5C. */
void mp_label_init(MpLabel *label) {
    mp_widget_init();
    label->color_override = 0;
}
