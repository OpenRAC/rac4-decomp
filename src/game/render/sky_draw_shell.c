/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 sky_draw_textured_strip_shell(void *);
s32 sky_draw_untextured_shell(void *);

extern void *sprite_state_short_view[];

/* Draws one sky shell, using the textured path when bit 0 of its flags is set. */
void sky_draw_shell(s32 shell) {
    void *ptr;
    void *data;
    u16 flag;

    ptr = sprite_state_short_view[0];
    if (shell < *(s16 *)((u8 *)ptr + 0x6)) {
        data = *(void **)((u8 *)ptr + (shell << 2) + 0x20);
        flag = *(u16 *)((u8 *)data + 0x2);
        if (flag & 1) {
            sky_draw_untextured_shell(data);
        } else {
            sky_draw_textured_strip_shell(data);
        }
    }
}
