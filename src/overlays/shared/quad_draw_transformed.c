/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    vu0_q *corners;
    s32 f4;
    s32 f8;
} QuadPrimitive;

extern u8 D_00242140[];
extern s32 D_00222B98;
extern void vu1_sprite_program_setup(void);
extern void func_L00_005B5040(void *);
extern void vu1_add_primitive_packet(s32, vu0_q *, s32, s32, s32, s32);

/* Moves the four corners of a quad by a matrix and draws it. */
void quad_draw_transformed(QuadPrimitive *quad, vu0_q *m, s32 arg2) {
    vu0_q out[5];
    s32 i;

    if (D_00242140[0] == 0) {
        vu1_sprite_program_setup();
    } else {
        if (D_00222B98 != 8) {
            vu1_sprite_program_setup();
            func_L00_005B5040(D_00242140);
        }
    }
    {
        s32 wait = 4;
        while (--wait != -1) {
        }
    }
    for (i = 0; i < 4; i++) {
        out[i] = vu0_turn_point(quad->corners[i], m, m[3]);
    }
    vu1_add_primitive_packet(4, out, quad->f4, quad->f8, arg2, 1);
}
