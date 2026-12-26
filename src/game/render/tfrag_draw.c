/* cflags: @divpad -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern vu0_q camera_position;
extern s32 *display_list_cursor;
extern s32 *tfrag_texture_upload_tag;
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
extern void vif_add_unpack_data(u32, s32, u32);
extern void func_004FE4A0(void);
extern void flush_cache(s32);
extern void tfrag_build_draw_chain(void);
extern void tfrag_upload_textures(void);
extern void func_004FE4D8(void);
extern u8 tfrag_drawn_piece_list[];
extern void dma_start_from_scratchpad(void *, s32, s32);

/* The unit matrix, each row the next one turned by a lane. */
static __inline__ void unit_matrix(vu0_q *m) {
    vu0_q w = vu0_unit_r();
    vu0_q z = vu0_rotate_lanes(w);
    vu0_q y = vu0_rotate_lanes(z);
    vu0_q x = vu0_rotate_lanes(y);

    m[3] = w;
    m[2] = z;
    m[1] = y;
    m[0] = x;
}

/* The product of two matrices, out = b * a. */
static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q x = a[0], y = a[1], z = a[2], w = a[3];
    vu0_q r0, r1, r2, r3;
    s32 acc;

    r0 = vu0_turn4_row(b[0], x, y, z, w, acc);
    r1 = vu0_turn4_row(b[1], x, y, z, w, acc);
    r2 = vu0_turn4_row(b[2], x, y, z, w, acc);
    r3 = vu0_turn4_row(b[3], x, y, z, w, acc);
    out[0] = r0;
    out[1] = r1;
    out[2] = r2;
    out[3] = r3;
}

/* Remembers the packet's start and leaves room for four words. */
static __inline__ void mark(void) {
    s32 *q = display_list_cursor;

    tfrag_texture_upload_tag = q;
    q += 4;
    display_list_cursor = q;
}

/* Builds the view matrix, sends it to the vector unit, uploads the terrain textures and draws
   the terrain. */
void tfrag_draw(void) {
    vu0_q m[4];

    unit_matrix(m);
    m[3] = vu0_set_w(vu0_scale_xyz(camera_position, vu0_const_x(0xC4800000)), vu0_w_bits(0x3F800000));
    multiply(m, &camera_position - 16, m);

    vram_alloc_ptr = vram_alloc_base;
    mark();
    vif_add_unpack_data(5, (s32)m, 4);
    vif_add_unpack_data(0x14D, (s32)m, 4);
    func_004FE4A0();
    flush_cache(0);
    tfrag_build_draw_chain();
    tfrag_upload_textures();
    func_004FE4D8();
    dma_start_from_scratchpad(tfrag_drawn_piece_list, 0x3000, 0x40);
}
