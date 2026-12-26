/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 texture_uploads_frame_begin(s32);
s32 dma_close_draw_section();
s32 loading_splash_mp_draw_label();
s32 loading_splash_mp_draw_backdrop();

/* Draws the multiplayer loading splash: starts a texture upload section, calls two drawing
   routines and closes the section. */
void loading_splash_mp_draw(void) {
    texture_uploads_frame_begin(1);
    loading_splash_mp_draw_backdrop();
    loading_splash_mp_draw_label();
    dma_close_draw_section();
}
