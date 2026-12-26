/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "pal/net_text_layout.h"
#include "names/net.h"

/* Resets the text layout and initializes each allocated line record. */
void text_area_tag_reset_lines(NetTextContext *p)
{
    s32 i;

    p->fFC = 1;
    p->fD8 = 0;
    p->f104 = p->f18 + 7.0f;
    p->fCC = 0;
    p->f108 = p->f1C - 2.0f;
    p->fD0 = 0;
    p->fDC = 0;
    p->fE0 = 0;
    p->fE4 = 0;
    p->fE8 = 0;
    p->fEC = 0;
    p->fF0 = 0;
    p->fF8 = 0;
    p->f10C = 0;
    for (i = 0; i < p->fBC; ++i) {
        if (i == 0)
            p->f118[0].f0 = 0;
        else
            p->f118[i].f0 = -1;
        p->f118[i].f2 = 0;
    }
}
