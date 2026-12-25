/* cflags: @divpad -G16 -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    vu0_q position; /* w is the size */
    vu0_q normal;
} Mark;

typedef struct {
    vu0_q *corners;
    s32 *colors;
    void *tex;
} Quad;

extern s32 mark_count;
extern Quad D_00222250;
extern u8 D_004B1210[];
extern vu0_q D_004C4930[];
extern Mark map_marks[];

extern void gs_set_texture(void *context, s32 texture);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *context, s32 flags);

static __inline__ u8 *entry(u8 *table, s32 i) {
    return table + i * 0x20;
}

/* The three lanes of a vector times the w lane of another. */
static __inline__ vu0_q vu0_scale_w(vu0_q v, vu0_q w) {
    __asm__("vmulw.xyz %0, %0, %1w" : "+j"(v) : "j"(w));
    return v;
}

static __inline__ void set_color(s32 color) {
    D_00222250.colors[0] = color;
    D_00222250.colors[1] = color;
    D_00222250.colors[2] = color;
    D_00222250.colors[3] = color;
}

/* A copy of a vector that is read by its address. */
static __inline__ vu0_q copy_of(const vu0_q *v) {
    return *v;
}

/* Draws each stored mark as a flat square facing along its normal, sized by the w lane of its
   position. */
void mark_squares_draw(void) {
    s32 i, j;
    vu0_q *unit_corners;

    if (mark_count != 0) {
        gs_set_texture(&D_00222250, 0);
        gs_set_blend_mode(&D_00222250, 2, 2, 1);
        copy_aligned(D_00222250.tex, entry(D_004B1210, 3), 0x20);
        unit_corners = D_004C4930;
        set_color(0x40808080);
        for (i = 0; i < mark_count; i++) {
            vu0_q normal = (&map_marks[0].normal)[i * 2];
            vu0_q mark, position, zero;

            vu0_normalize(&normal);
            mark = (&map_marks[0].position)[i * 2];
            position = copy_of(&mark);
            zero = vu0_const_x(0);
            for (j = 0; j < 4; j++) {
                vu0_q corner = vu0_set_z(unit_corners[j], zero);

                D_00222250.corners[j] = vu0_add_xyz(position, vu0_scale_w(vu0_cross_xyz(normal, corner, normal), mark));
            }
            draw_buffers_submit_quad(&D_00222250, 1);
        }
    }
}
