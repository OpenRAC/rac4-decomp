/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0000[0x20];
    vu0_q basis[4];
    u8 pad0060[0xA0 - 0x60];
    vu0_q position;
    u8 pad00B0[0x204 - 0xB0];
    f32 f204;
    u8 pad0208[0x218 - 0x208];
    f32 f218;
    u8 pad021C[4];
    f32 f220;
    u8 f224;
    u8 f225;
    u8 pad0226[2];
    f32 f228;
    f32 f22C;
    s32 f230;
    u8 pad0234[0x2F0 - 0x234];
    s32 f2F0;
    u8 pad02F4[0x2672 - 0x2F4];
    u8 f2672;
    u8 pad2673[0x2EF0 - 0x2673];
    void *f2EF0;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 f2F10;
} Hero;

typedef struct {
    u8 pad00[0x18];
    void *f18;
    u8 pad1C[4];
    u8 pad20[0x30];
} Hit;

extern void func_L00_006C28D8(Hero *);
extern s32 func_005148B0(Hero *, f32 *, f32, f32);
extern f32 func_004539F0(f32, f32);
extern s32 func_004776D8(void *);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_004420A0(vu0_q *, s32, s32, f32);
extern s32 D_0021DDB8;
extern Hit D_0023EB40;
extern vu0_q D_0023EB60[];
extern vu0_q D_0023EB80[];

/* The length of a vector's x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The distance between two points. */
static __inline__ f32 distance(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(*a, *b);
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(d, d), vu0_ones(), acc), saved));
}

/* Places a point given in the hero's own axes. */
static __inline__ void place_point(const Hero *hero, const vu0_q *basis, vu0_q *out, vu0_q offset) {
    vu0_q turned[1];

    *out = offset;
    *out = turned[0] = vu0_turn4(*out, basis);
    *out = vu0_add_xyz(*out, hero->position);
}

/* Looks at the surroundings in front of the hero. In every third frame it looks for a wall within 4 units and keeps
 * its distance, its slope and whether it is an object; in every fifth frame it looks for a drop of more than 3 units
 * with room to reach over the edge, and keeps its depth. */
void func_L00_006C7D50(Hero *hero) {
    vu0_q top, bottom, probe, forward;
    f32 depth, offset;
    s32 hit;

    if (hero->f2672 != 0) {
        return;
    }
    func_L00_006C28D8(hero);
    if ((D_0021DDB8 + hero->f2F10) % 3 == 0) {
        hero->f218 = 4.0f;
        hero->f224 = 0;
        hero->f225 = 0;
        if (func_005148B0(hero, &hero->f218, 0.7f, 4.0f)) {
            hero->f220 = func_004539F0(vec_z(D_0023EB80[0]), length_xy(D_0023EB80[0]));
            if (D_0023EB40.f18 != 0) {
                hero->f225 = 1;
                if (func_004776D8(D_0023EB40.f18)) {
                    hero->f224 = 1;
                }
            }
        }
    }
    if ((D_0021DDB8 + hero->f2F10) % 5 == 0) {
        hero->f230 = 0;
        hero->f228 = 0.0f;
        if (hero->f2F0 == 0) {
            return;
        }
        forward = vu0_pair_const_q(0x3F8CCCCD, 0);
        place_point(hero, hero->basis, &top, vu0_join(forward, vu0_pair_const_q(0x3F800000, 0)));
        place_point(hero, hero->basis, &bottom, vu0_join(forward, vu0_pair_const_q(0xC1A00000, 0)));
        bottom = vu0_max_z(bottom, vu0_const_x(0x3F000000));
        depth = 20.0f;
        hit = func_00441088(&top, &bottom, 2, hero->f2EF0, 0);
        if (hit) {
            depth = distance(&top, D_0023EB60);
        }
        if (!hit || depth > 3.0f) {
            offset = -0.4f;
            do {
                place_point(hero, hero->basis, &probe, vu0_join(vu0_pair_mixed(offset + 1.1f, 0.0f), vu0_pair_const_q(0, 0)));
                if (!func_004420A0(&probe, 2, 0, hero->f204)) {
                    hero->f230 = 1;
                    if (!hit) {
                        hero->f228 = 20.0f;
                    } else {
                        hero->f228 = depth;
                    }
                    hero->f22C = hero->f204 + offset > 0.0f ? hero->f204 + offset : 0.0f;
                    return;
                }
                offset += 0.1f;
            } while (offset < 0.5f);
        }
    }
}
