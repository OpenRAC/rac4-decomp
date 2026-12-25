/* cflags: @divpad -mvu0-use-vf0-vf7 */
/* PAL near miss. MATCH, only with a register pin marked FAKEMATCH.
 * Check: python3 tools/check_func.py --version pal func_00493228 nonmatching/pal/game/func_00493228.c --diff */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    s32 pad0;
    f32 growth;
    f32 age;
    f32 alpha;
    vu0_q velocity;
} Vars;

typedef struct {
    u8 f0;
    u8 blend;
    u8 texture;
    u8 render;
    u32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern u8 *D_00270A88[];
extern vu0_q D_0021F4A0;
extern Particle *func_00491450(s32);
extern s32 func_001633D8(void);
extern f32 func_00472EB8(f32, f32);

/* The three rows of a frame and the last row of the unit matrix. */
static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = ({ vu0_q one = vu0_vf0; one; });
}

/* Spawns a warm spark within 0.03 of position that falls away; with a frame the offset and the velocity are turned
 * by it, without one the velocity is random (do { } while (0) keeps its order). raw is read before it is set, as on
 * the disc: only its w is left. */
void func_00493228(vu0_q *position, vu0_q *basis, f32 spread) {
    Particle *p = func_00491450(0x1C);

    if (p != 0) {
        Vars *vars = &p->vars;
        vu0_q rows[4];
        vu0_q turned[1];
        vu0_q raw[1];
        vu0_q offset;
        f32 x, y;
        s32 red, green, blue;
        s32 acc;

        x = func_00472EB8(-0.03f, 0.03f);
        y = func_00472EB8(-0.03f, 0.03f);
        offset = vu0_set_xyz(raw[0], vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0)));
        if (basis != 0) {
            copy_rows(rows, basis);
            turned[0] = vu0_turn4_row(offset, rows[0], rows[1], rows[2], rows[3], acc);
            p->position = vu0_add_xyz(turned[0], *position);
        } else {
            p->position = vu0_add_xyz(offset, *position);
        }
        p->position = vu0_sub_z(p->position, vu0_const_x(0x3D4CCCCD));
        red = func_001633D8() % 96;
        if (red == 0) {
            red = 1;
        }
        green = func_001633D8() % red % 64;
        if (green == 0) {
            green = 1;
        }
        blue = func_001633D8() % green % 48;
        p->color = (red + 143) | ((green + 143) << 8) | ((blue + 111) << 16);
        p->kind = 0x44;
        p->render = 0x48;
        p->blend = 0;
        p->angle = 0;
        p->texture = *D_00270A88[0];
        vars->growth = func_00472EB8(0.0f, 0.0223456f) + 0.00001f;
        p->size = func_00472EB8(10080.0f, 19950.0f);
        vars->age = 0.0f;
        p->life = 0xD2;
        vars->alpha = 1.0f;
        if (basis != 0) {
            vu0_q velocity;
            vu0_q side;
            vu0_q up;
            register vu0_q *from __asm__("$2"); /* FAKEMATCH: a pin; local-alloc widens the life of the address by one and gives it $v1. */

            side = basis[1];
            up = basis[2];
            from = &D_0021F4A0;
            velocity = *from;
            do {
                velocity = vu0_set_z(velocity, vu0_const_x(0xBB23D70A));
                velocity = vu0_set_x(velocity, vu0_float_x(spread));
            } while (0);
            __asm__("" : "+j"(side)); /* FAKEMATCH: an empty asm; local-alloc gives $vf3 to the row with the shorter life (up), one more mention of side puts it first. */
            vars->velocity = vu0_turn4_row(velocity, basis[0], side, up, vu0_vf0, acc);
        } else {
            f32 x = func_00472EB8(-spread, spread);
            f32 y = func_00472EB8(-spread, spread);

            vars->velocity = vu0_set_xyz(vars->velocity, vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0xBB23D70A, 0)));
        }
    }
}
