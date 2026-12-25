/* cflags: -mvu0-use-vf0-vf8 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    vu0_q rows[3];
    vu0_q pos;
} Matrix;

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x33C];
    Moby *f33C;
} Vars;

struct Moby {
    u8 pad0[0xC];
    f32 fC;
    vu0_q pos;
    u8 f20;
    u8 pad21[0x10];
    u8 drawn;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x1E];
    u8 f54;
    u8 pad55[0x57];
    Vars *fAC;
    u8 padB0[0xC];
    s16 fBC;
    u8 padBE[2];
    vu0_q basis[3];
};

typedef struct {
    u8 pad0[0x20];
    vu0_q f20[3];
    u8 pad50[0x10];
    vu0_q f60[3];
    u8 pad90[0x10];
    vu0_q fA0;
    u8 padB0[0x50];
    vu0_q f100;
    u8 pad110[0x1A00];
    Matrix f1B10;
    Matrix f1B50;
    Matrix f1B90;
    Matrix f1BD0;
    u8 pad1C10[0x6E0];
    Moby *weapon_moby;
    Moby *second_weapon_moby;
    u8 pad22F8[0x12];
    u8 f230A;
    u8 pad230B[0xD];
    s32 weapon_id;
    u8 pad231C[0x2B0];
    s32 state;
    u8 pad25D0[0x864];
    s16 f2E34;
    u8 pad2E36[0xB2];
    Moby *carried_moby;
    u8 pad2EEC[4];
    Moby *own_moby;
} Player;

extern void hero_held_moby_set_drawn(Player *player, Moby *moby);
extern void func_L00_005E4298(Moby *moby);
extern void moby_attach_to_joint(Moby *moby, Moby *other, s32 a, s32 b);

/* Copies the three rows of a matrix. */
static inline void copy_rows(vu0_q *to, const vu0_q *from) {
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

/* Makes a moby drawn: sets the byte at +0x31 and clears bit 0 of its flags. */
static inline void hide(Moby *moby) {
    moby->drawn = 1;
    moby->f34 &= 0xFFFE;
}

/* x, but not under low. */
static inline f32 at_least(f32 x, f32 low) {
    return x < low ? low : x;
}

/* The three rows of the unit matrix. */
static inline void identity(vu0_q *rows) {
    vu0_q v = vu0_rotated_axis();

    rows[2] = v;
    v = vu0_rotate_lanes(v);
    rows[1] = v;
    v = vu0_rotate_lanes(v);
    rows[0] = v;
}

/* Scales a row of the matrix to a length. */
static inline void scale_row(vu0_q *rows, s32 i, f32 length) {
    vu0_q *to = rows;

    to[i] = vu0_resize_at(&to[i], length);
}

/* The matrix by turned by m; one ACC for all rows. */
#define multiply(out, m, by) multiply_acc(out, m, by, &acc)
static inline void multiply_acc(vu0_q *out, const vu0_q *m, const vu0_q *by, s32 *acc) {
    vu0_q a = by[0], b = by[1], c = by[2];
    vu0_q x = m[0], y = m[1], z = m[2];

    out[0] = vu0_turn_row(a, x, y, z, *acc);
    out[1] = vu0_turn_row(b, x, y, z, *acc);
    out[2] = vu0_turn_row(c, x, y, z, *acc);
}

/* Puts the held weapon and its second part at the hero's hand; one that is seen in the first person is squeezed along the
 * view, and hidden when it is too thin. */
void hero_held_weapon_attach(Player *player, s32 view) {
    Moby *weapon = player->weapon_moby;

    if (weapon != NULL) {
        s32 two_parts = 2;

        if (player->carried_moby != NULL) {
            Matrix *hand = view ? &player->f1B10 : &player->f1B90;

            copy_rows(player->carried_moby->basis, hand->rows);
            player->carried_moby->pos = hand->pos;
        }
        if (weapon->fBC == 0x23FA) {
            if (player->f230A == 0) {
                if (view) {
                    hero_held_moby_set_drawn(player, weapon);
                    return;
                }
                hide(weapon);
                return;
            }
        } else if (player->f230A == 0) {
            Matrix *hand = view ? &player->f1B10 : &player->f1B90;

            copy_rows(weapon->basis, hand->rows);
            weapon->pos = hand->pos;
            if (player->weapon_id == two_parts) {
                hand = view ? &player->f1B10 : &player->f1B90;
                copy_rows(player->weapon_moby->basis, hand->rows);
                player->weapon_moby->pos = hand->pos;
                hand = view ? &player->f1B50 : &player->f1BD0;
                copy_rows(player->second_weapon_moby->basis, hand->rows);
                player->second_weapon_moby->pos = hand->pos;
            }
        }
        if (player->f2E34 != 0 && !view) {
            vu0_q rows[3];
            f32 size[4];
            s32 i;

            identity(rows);
            *(vu0_q *)size = player->f100;
            size[0] = at_least(size[0], 0.0001f);
            size[1] = at_least(size[1], 0.0001f);
            size[2] = at_least(size[2], 0.0001f);
            scale_row(rows, 0, size[0]);
            scale_row(rows, 1, size[0]);
            scale_row(rows, 2, size[0]);
            {
                vu0_q turn[3];
                s32 acc;

                multiply(turn, rows, player->f60);
                multiply(turn, player->f20, turn);
                for (i = 0; i < 2; i++) {
                    Moby *part = weapon;
    
                    if (i == 1) {
                        if (weapon->fBC == 0x2106) {
                            if (weapon->fAC != NULL) {
                                part = weapon->fAC->f33C;
                            }
                        } else {
                            part = player->second_weapon_moby;
                        }
                    }
                    if (part != NULL) {
                        multiply(part->basis, turn, part->basis);
                        part->pos = vu0_add_xyz(vu0_turn(vu0_sub_xyz(part->pos, player->fA0), turn), player->fA0);
                        if (*(f32 *)&player->f100 < 0.1f) {
                            part->f34 |= 0x41;
                        }
                    }
                }
            }
        }
        func_L00_005E4298(weapon);
        if (player->own_moby->f54 == 0x35 || player->own_moby->f54 == 0x36) {
            weapon->fC += 1800.0f;
        }
        if (weapon->fBC == 0x2106 && (player->f2E34 == 0 || view)) {
            if (player->state != 0x91 && player->state != 0x13 && player->state != 0x14) {
                hide(weapon);
            }
            if (player->weapon_id == 0xF && player->weapon_moby->f20 == 1) {
                moby_attach_to_joint(player->weapon_moby, player->weapon_moby->fAC->f33C, 1, 0);
            }
        }
    }
}
