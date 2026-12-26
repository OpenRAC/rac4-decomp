/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MpTextRow MpTextRow;
struct MpTextRow {
    char _p0[0x50];
    s32 is_clipping;
    f32 clip_width;
};

/* Stores the width and turns fitting on unless it is 0. */
void mp_text_row_set_clip_width(MpTextRow *row, f32 width) {
    s32 var_v0;

    var_v0 = 1;
    row->clip_width = width;
    if (width == 0.0f) {
        var_v0 = 0;
    }
    row->is_clipping = var_v0;
}
