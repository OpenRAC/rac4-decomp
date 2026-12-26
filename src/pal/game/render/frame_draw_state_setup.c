#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Cam {
    u8 pad0[0x240];
    s32 x240;
    s32 x244;
    s32 x248;
    s32 x24C;
    s32 x250;
    s32 x254;
    s32 x258;
} Cam;

typedef struct Pk {
    u8 pad0[0x10];
    u64 x10;
    u8 pad18[8];
    u64 x20;
} Pk;

extern u32 *display_list_cursor;
extern Cam view_render_params;
extern u8 frame_draw_state_gif_packet[];
extern u8 frame_env_gif_packet[];
extern Pk scissor_gif_packet;

extern void copy_aligned(void *d, void *s, s32 n);
extern void gs_add_register_write(s32 a, u64 b, s32 c);

// Writes three DMA tags to the packet at `display_list_cursor`, fills two qwords of `scissor_gif_packet` from `view_render_params` and copies 0x30 bytes to the packet.
void frame_draw_state_setup(void) {
    Cam *c;
    Pk *p;
    u64 w;

    display_list_cursor[0] = 0x30000013;
    display_list_cursor[1] = (u32)frame_draw_state_gif_packet;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000013;
    display_list_cursor += 4;
    display_list_cursor[0] = 0x30000009;
    display_list_cursor[1] = (u32)frame_env_gif_packet;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000009;
    display_list_cursor += 4;
    display_list_cursor[0] = 0x10000003;
    display_list_cursor[1] = 0;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000003;
    c = &view_render_params;
    p = &scissor_gif_packet;
    p->x10 = (u64)c->x240 | ((u64)c->x244 << 16) | ((u64)c->x248 << 32) | ((u64)c->x24C << 48);
    display_list_cursor += 4;
    p->x20 = (u64)c->x240 | ((u64)c->x244 << 16) | ((u64)c->x248 << 32) | ((u64)c->x24C << 48);
    copy_aligned(display_list_cursor, p, 0x30);
    display_list_cursor += 0xC;
    gs_add_register_write(0x3D, (u64)c->x250 | ((u64)c->x254 << 8) | ((u64)c->x258 << 16), 0);
    gs_add_register_write(0x51, 0, 0);
}
