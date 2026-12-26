/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad000[0x190];
    vu0_q f190;
    vu0_q f1A0;
    u8 pad1B0[0x220 - 0x1B0];
    f32 f220;
    u8 pad224[0x238 - 0x224];
    f32 near_fog_intensity;
    f32 far_fog_intensity;
    s32 scissor_left;
    s32 scissor_right;
    s32 scissor_top;
    s32 scissor_bottom;
} ViewRenderParams;

extern vu0_q camera_position[];
extern ViewRenderParams view_render_params;
extern s32 loaded_vu1_program;
extern u16 sprite_vu1_program_size[];
extern u8 sprite_vu1_program_chain[];
extern u8 *display_list_cursor;
extern u64 scissor_gif_packet[];
f32 sprite_program_depth_offset = 0.0f;
extern void vu1_add_data_ref(u8 *, u32);
extern void display_list_add_draw_env(void);

/* A matrix that scales all three axes by 1024. */
static __inline__ void scale_uniform(vu0_q *m) {
    vu0_q base[1], zero;

    zero = vu0_clear_xyz(zero);
    base[0] = zero;
    m[2] = vu0_rotate_lanes(vu0_set_w(zero, vu0_w_const(0x4480)));
    m[1] = vu0_rotate_lanes(m[2]);
    m[0] = vu0_rotate_lanes(m[1]);
    vu0_store_axis(&m[3]);
}

/* The product of two matrices: the four rows of a turned by b. */
static __inline__ void transform_rows(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q x, y, z, w, r0, r1, r2, r3;
    s32 acc;

    x = b[0]; y = b[1]; z = b[2]; w = b[3];r0 = a[0]; r1 = a[1]; r2 = a[2]; r3 = a[3];
    out[0] = vu0_turn4_row(r0, x, y, z, w, acc);
    out[1] = vu0_turn4_row(r1, x, y, z, w, acc);
    out[2] = vu0_turn4_row(r2, x, y, z, w, acc);
    out[3] = vu0_turn4_row(r3, x, y, z, w, acc);
}

/* Loads VU1 program 8 if it is not loaded yet, then queues its setup data: two matrices made from the
 * camera's, a uniform scale of 1024 and the view constants, and writes the scissor words in two places.
 * zero is read before it is set, as on the disc: its w is what the register held. */
void vu1_sprite_program_setup(void) {
    vu0_q scale[4];
    u8 *packet;
    u8 *q;
    ViewRenderParams *view;

    scale_uniform(scale);
    scale[3] = vu0_set_w(vu0_scale_lit(camera_position[0], -1024.0f), vu0_w_const(0x3F80));
    if (loaded_vu1_program != 8) {
        vu1_add_data_ref(sprite_vu1_program_chain, sprite_vu1_program_size[0]);
        loaded_vu1_program = 8;
    }
    *(s32 *)(display_list_cursor + 0) = 0x10000000;
    *(s32 *)(display_list_cursor + 4) = 0;
    *(s32 *)(display_list_cursor + 8) = 0x11000000;
    *(s32 *)(display_list_cursor + 0xC) = 0x1000404;
    packet = display_list_cursor;
    *(s32 *)(packet + 0x10) = 0;
    *(s32 *)(packet + 0x14) = 0;
    *(s32 *)(packet + 0x18) = 0;
    *(s32 *)(packet + 0x1C) = 0x6C0C43A4;
    q = packet + 0x20;
    transform_rows((vu0_q *)q, scale, camera_position - 16);
    *(f32 *)(packet + 0x58) += sprite_program_depth_offset;
    q = packet + 0x60;
    transform_rows((vu0_q *)q, scale, camera_position - 8);
    *(f32 *)(packet + 0x98) += sprite_program_depth_offset;
    view = &view_render_params;
    *(s32 *)(packet + 0xA0) = 0x8000;
    *(s32 *)(packet + 0xA4) = 0x303EC000;
    *(s32 *)(packet + 0xA8) = 0x412;
    *(f32 *)(packet + 0xAC) = view->f220;
    *(vu0_q *)(packet + 0xB0) = view->f190;
    *(vu0_q *)(packet + 0xC0) = view->f1A0;
    *(f32 *)(packet + 0xD0) = view->far_fog_intensity;
    *(f32 *)(packet + 0xD4) = view->near_fog_intensity;
    *(s32 *)(packet + 0xE0) = 0x3000000;
    *(s32 *)(packet + 0xE4) = 0x20001D2;
    *(s32 *)(packet + 0xE8) = 0x15000000;
    *(s32 *)(packet + 0xD8) = 0;
    *(s32 *)(packet + 0xDC) = 0;
    *(s32 *)(packet + 0xEC) = 0;
    q = packet + 0xF0;
    *(s32 *)display_list_cursor |= ((q - display_list_cursor) >> 4) - 1;
    display_list_cursor = q;
    scissor_gif_packet[2] = (u64)view->scissor_left | ((u64)view->scissor_right << 16) | ((u64)view->scissor_top << 32) | ((u64)view->scissor_bottom << 48);
    scissor_gif_packet[4] = (u64)view->scissor_left | ((u64)view->scissor_right << 16) | ((u64)view->scissor_top << 32) | ((u64)view->scissor_bottom << 48);
    display_list_add_draw_env();
}
