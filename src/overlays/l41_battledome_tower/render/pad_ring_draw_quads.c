/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    vu0_q v[4];
    u8 p40[0x50];
} Quad;

extern vu0_q quad_corners;
extern void gfx_draw_textured_quad(vu0_q *, Quad *, s32, s32);

/* Draws a ring of quads: turns each quad's far edge by the matrix, then draws the ring segment by
   segment, turning alternate edges by twice that rotation to make the next one. */
void pad_ring_draw_quads(Quad *quads, s32 count, const vu0_q *m, s32 segments, s32 drawArg)
{
    vu0_q twice[3];
    s32 i;
    s32 segment;
    s32 edge;
    s32 q;
    s32 acc;

    for (i = 0; i < count; i++) {
        quads[i].v[2] = vu0_turn(quads[i].v[2], m);
        quads[i].v[3] = vu0_turn(quads[i].v[3], m);
    }
    twice[0] = vu0_turn_row(m[0], m[0], m[1], m[2], acc);
    twice[1] = vu0_turn_row(m[1], m[0], m[1], m[2], acc);
    twice[2] = vu0_turn_row(m[2], m[0], m[1], m[2], acc);
    for (segment = 0; segment < segments; segment++) {
        edge = segment & 1 ? 2 : 0;
        for (q = 0; q < count; q++) {
            vu0_q *ends = &quads[q].v[edge];

            ends[0] = vu0_turn_acc(ends[0], twice, acc);
            ends[1] = vu0_turn_acc(ends[1], twice, acc);
            gfx_draw_textured_quad(&quad_corners, &quads[q], drawArg, 1);
        }
    }
}
