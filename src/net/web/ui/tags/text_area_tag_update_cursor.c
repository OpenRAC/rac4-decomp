/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "pal/net_text_layout.h"
#include "names/net.h"

extern f32 text_area_tag_measure_range(u8 *, s32, u8 *, s32, s32);
extern void text_area_tag_update_vertical_targets(NetTextContext *);

/* Recomputes the cursor location from the text and selected line. */
void text_area_tag_update_cursor(NetTextContext *p, s32 a1)
{
    f32 width;

    p->f108 = p->f1C +
        (f32)(s32)((u32)p->fF4 - (u32)p->fF0) *
        p->f164 - 2.0f;
    if (p->fD4 > p->fB8) {
        if (p->fF4 < 0)
            p->fF4 = 0;
        p->fD4 = p->f118[p->fF4].f2;
    }
    width = text_area_tag_measure_range((u8 *)p, a1, p->fB4,
                          p->f118[p->fF4].f0,
                          p->fD4);
    p->f104 = p->f18 + width + 7.0f;
    text_area_tag_update_vertical_targets(p);
}
