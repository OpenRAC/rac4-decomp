#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void fill_words(void *, s32, s32);
extern u8 D_00306F28[];
extern u8 D_00306F28__lui[];
extern u8 ui_player_boxes[];

/* Clears all box, window and list-related widget records and sets the flags at 0xF4 and 0xFC of
   each two-window pair. */
void ui_widgets_reset(void)
{
    s32 i;
    s32 j;
    u8 *p;
    s32 q;
    s32 end;
    s32 one;

    fill_words(D_00306F28, 0, 0x1B0);
    fill_words(ui_player_boxes, 0, 0x800);
    for (i = 0; i < 4; i++) {
        p = ui_player_boxes + (i << 9);
        for (j = 1; j >= 0; j--) {
            p[0xF4] = 1;
            p[0xFC] = 1;
            p += 0x3C;
        }
    }
    one = 1;
    q = (s32)D_00306F28__lui;
    end = q + 0x78;
    *(u8 *)(q + 0xF8) = one;
    for (;;) {
        *(u8 *)(q + 0x100) = one;
        q += 0x3C;
        if (q >= end) {
            break;
        }
        *(u8 *)(q + 0xF8) = one;
    }
}
