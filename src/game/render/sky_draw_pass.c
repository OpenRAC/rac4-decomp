#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

void sky_draw(void);
void sky_draw_begin(void);
void sky_draw_end(void);
void gs_add_register_write(u32 a0, u64 a1, s32 a2);

extern s32 vram_depth_buffer_address_short_view[];
#define D_1DFCF8 (D_1DFCF8_[0])

/* Appends three fixed display list parts and then sets the depth test and depth buffer
   registers. */
void sky_draw_pass(void) {
    sky_draw_begin();
    sky_draw();
    sky_draw_end();
    gs_add_register_write(0x47U, 0x5360BU, 0);
    gs_add_register_write(0x4EU, 0x01000000 | ((s32) vram_depth_buffer_address_short >> 0xD), 0);
}
