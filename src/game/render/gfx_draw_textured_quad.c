/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q corner[4];
    u32 color[4];
    f32 uv[4][2];
    u64 registers[4];
} Quad;
typedef struct {
    u8 prefix[0x10];
    u64 value;
    u8 tail[8];
} Texture;
typedef struct {
    u8 prefix[0x10];
    u64 key;
    u8 pad18[8];
    u64 key20;
    u8 pad28[8];
} Blend;

extern u8 gs_state_cache[];
extern Texture gs_clamp_mode_packets[];
extern Blend gs_blend_mode_packets[];
extern void fx_quad_draw(Quad *, vu0_q *, s32);
extern void gs_set_tex0_cached(void *, u64);
extern void gs_set_register_cached(void *, s32, u64, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_clamp_mode(void *, s32);
extern void draw_arrays_submit(void *, s32, const void *, const void *, const void *, s32, s32);

/* Draws a textured quad: picks the known texture and blend settings, or sends its own, then the corners, turned by the matrix if there is one. */
void gfx_draw_textured_quad(void *list, Quad *quad, vu0_q *matrix, s32 flags) {
    s32 texture;
    s32 i;

    if (!gs_state_cache[0]) {
        fx_quad_draw(quad, matrix, flags);
        return;
    }
    gs_set_tex0_cached(list, quad->registers[1]);
    texture = 0;
    for (i = 1; i < 5; i++) {
        if (quad->registers[0] == gs_clamp_mode_packets[i].value) {
            texture = i;
            break;
        }
    }
    if (i == 5) {
        gs_set_register_cached(list, 8, quad->registers[0], 0);
        texture = 0;
    }
    for (i = 0; i < 15; i++) {
        Blend *blend = &gs_blend_mode_packets[i];
        if (*(u8 *)&quad->registers[3] == *(u8 *)&blend->key) {
            gs_set_blend_mode(list, i, texture, 1);
            break;
        }
    }
    if (i == 15) {
        gs_set_register_cached(list, 0x42, quad->registers[3], 0);
        gs_set_clamp_mode(list, texture);
    }
    if (matrix) {
        vu0_q corners[4];
        vu0_q *from, *to;
        /* A countdown that does nothing; the disc has it too. */
        s32 left = 3;

        do {
            left--;
        } while (left != -1);
        from = quad->corner;
        to = corners;
        for (i = 0; i < 4; i++) {
            vu0_q corner[1];
            corner[0] = vu0_turn4(*from++, matrix);
            *to++ = corner[0];
        }
        draw_arrays_submit(list, 4, corners, quad->color, quad->uv, 1, 1);
    } else {
        draw_arrays_submit(list, 4, quad, quad->color, quad->uv, 1, 1);
    }
}
