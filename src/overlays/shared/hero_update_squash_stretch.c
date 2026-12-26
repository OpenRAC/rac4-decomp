/* cflags: @divpad -mvu0-use-vf0-vf9 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef union {
    vu0_q q;
    f32 f[4];
} Scale;

typedef struct {
    u8 pad000[0x33C];
    Moby *held;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 kind;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];
};

typedef struct {
    Moby *first;
    Moby *second;
    u8 pad08[0x50 - 0x08];
} Slot;

typedef struct {
    u8 pad0000[0x20];
    vu0_q turn[3];
    u8 pad0050[0x60 - 0x50];
    vu0_q back[3];
    u8 pad0090[0xA0 - 0x90];
    vu0_q position;
    u8 pad00B0[0x100 - 0xB0];
    Scale scale;
    u8 pad0110[0x22F0 - 0x110];
    Slot slots[6];
    u8 pad24D0[0x25C4 - 0x24D0];
    f32 rate;
    u8 pad25C8[0x2E34 - 0x25C8];
    s16 scaled;
    u8 pad2E36[0x2EF0 - 0x2E36];
    Moby *body;
} Hero;

extern f32 seconds_per_frame;
extern f32 math_approach(f32 *, f32, f32);

/* out = the rows of v, each turned by m. */
#define turn_rows(out, m, v)                         \
    {                                                \
        vu0_q x = (m)[0], y = (m)[1], z = (m)[2];    \
        vu0_q a = (v)[0], b = (v)[1], c = (v)[2];    \
                                                     \
        (out)[0] = vu0_turn_row(a, x, y, z, acc);    \
        (out)[1] = vu0_turn_row(b, x, y, z, acc);    \
        (out)[2] = vu0_turn_row(c, x, y, z, acc);    \
    }

/* Gives row i of a matrix a length. */
static __inline__ void resize_row(vu0_q *rows, s32 i, f32 length) {
    rows[i] = vu0_resize_at(&rows[i], length);
}

/* How far the scale moves back in one frame. */
static __inline__ f32 step(Hero *hero) {
    f32 rate = seconds_per_frame * 4.0f;

    return rate * hero->rate;
}

/* While the hero is squashed or stretched, applies his scale in his own frame to his body and the things he holds, then eases
 * the scale back to 1 and stops once it has arrived. */
void hero_update_squash_stretch(Hero *hero) {
    vu0_q rows[3];
    Scale scale;

    if (hero->scaled == 0) {
        return;
    }
    rows[2] = vu0_rotated_axis();
    rows[1] = vu0_rotate_lanes(rows[2]);
    rows[0] = vu0_rotate_lanes(rows[1]);
    scale.q = hero->scale.q;
    scale.f[0] = scale.f[0] > 0.0001f ? scale.f[0] : 0.0001f;
    scale.f[1] = scale.f[1] > 0.0001f ? scale.f[1] : 0.0001f;
    scale.f[2] = scale.f[2] > 0.0001f ? scale.f[2] : 0.0001f;
    resize_row(rows, 0, scale.f[0]);
    resize_row(rows, 1, scale.f[1]);
    resize_row(rows, 2, scale.f[2]);
    {
        vu0_q world[3];
        s32 i;
        s32 j;
        s32 acc;
        u32 back_address = (u32)hero->back;
        u32 turn_address = (u32)hero->turn;
        const vu0_q *back = (const vu0_q *)back_address;
        const vu0_q *turn = (const vu0_q *)turn_address;
        vu0_q *basis;

        turn_rows(world, rows, back)
        turn_rows(world, turn, world)
        basis = hero->body->basis;
        turn_rows(basis, basis, rows)
        for (i = 0; i < 6; i++) {
            for (j = 0; j < 2; j++) {
                Moby *moby = *(Moby **)((u8 *)hero + i * 0x50 + 0x22F0);

                if (j == 1) {
                    if (moby != NULL && moby->kind == 0x2106) {
                        if (moby->vars != NULL) {
                            moby = moby->vars->held;
                        }
                    } else {
                        moby = *(Moby **)((u8 *)hero + i * 0x50 + 0x22F4);
                    }
                }
                if (moby != NULL) {
                    vu0_q offset;
                    vu0_q *held = moby->basis;

                    turn_rows(held, world, held)
                    offset = vu0_sub_xyz(moby->position, hero->position);
                    offset = vu0_rotate_resident(offset, world[0], world[1], world[2]);
                    moby->position = vu0_add_xyz(offset, hero->position);
                }
            }
        }
        if (hero->scale.f[0] == 1.0f && hero->scale.f[1] == 1.0f && hero->scale.f[2] == 1.0f) {
            hero->scaled = 0;
        }
    }
    math_approach(&hero->scale.f[0], 1.0f, step(hero));
    math_approach(&hero->scale.f[1], 1.0f, step(hero));
    math_approach(&hero->scale.f[2], 1.0f, step(hero));
}
