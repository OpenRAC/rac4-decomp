/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q matrix[4];
    vu0_q rows[4];
    vu0_q position;
    u8 padB0[0x250 - 0xB0];
    vu0_q up;
    u8 pad260[0x10];
    vu0_q normal;
    u8 pad280[0x2CC - 0x280];
    f32 f2CC;
    u8 pad2D0[0x2FE - 0x2D0];
    s16 f2FE;
    u8 pad300[0x3D6 - 0x300];
    s16 f3D6;
    u8 pad3D8[0x1A60 - 0x3D8];
    vu0_q f1A60;
    u8 pad1A70[0x1AE0 - 0x1A70];
    s32 f1AE0;
    u8 pad1AE4[0x25C4 - 0x1AE4];
    f32 f25C4;
    u8 pad25C8[0x2659 - 0x25C8];
    u8 f2659;
} Hero;

extern f32 hero_motion_rate_scale;
extern void moby_align_to_up(Hero *, vu0_q *, vu0_q *, s32, f32, f32, f32);

static __inline__ vu0_q turned(const vu0_q *v, const vu0_q *m) {
    return vu0_turn4(*v, m);
}

/* Turns the hero towards the up direction of the current mode, takes the vector at 0x1A60 along, and in mode 1 moves the
 * hero so that the point 0.8 along its own third axis stays where it was. up is set once more before it is read, and after
 * is stored and never read, as on the disc. */
void hero_tilt_toward_up(Hero *hero) {
    vu0_q turn[4];
    vu0_q after[1];
    vu0_q up[1];
    vu0_q before;
    vu0_q offset, flat, point, foot;
    f32 speed, limit;

    speed = hero_motion_rate_scale * 0.035f * hero->f25C4;
    limit = hero_motion_rate_scale * 0.3f * hero->f25C4;
    flat = vu0_pair_const_q(0, 0);
    up[0] = vu0_join(flat, vu0_pair_const_q(0x3F800000, 0));
    offset = vu0_join(flat, vu0_pair_const_q(0x3F4CCCCD, 0));
    point = offset;
    foot = turned(&point, hero->matrix);
    after[0] = foot;
    before = foot;
    up[0] = hero->up;
    if (hero->f2659 == 2) {
        up[0] = vu0_scale_xyz(hero->normal, vu0_const_x(0xBF800000));
    }
    if (hero->f2659 == 1 && (hero->f2FE < 8 || hero->f2CC < 1.0f)) {
        up[0] = hero->up;
    }
    if (hero->f2FE != 0 && hero->f3D6 != 0) {
        speed = limit = hero_motion_rate_scale * 0.001f * hero->f25C4;
    }
    if (hero->f1AE0 != 0) {
        hero->f1A60 = vu0_turn(hero->f1A60, hero->rows);
    }
    moby_align_to_up(hero, up, turn, 0, speed, limit, 0.0f);
    if (hero->f1AE0 != 0) {
        hero->f1A60 = vu0_turn(hero->f1A60, turn);
    }
    if (hero->f2659 == 1 && hero->f2FE != 0) {
        foot = turned(&offset, turn);
        after[0] = foot;
        hero->position = vu0_sub_xyz(hero->position, foot);
        point = vu0_add_xyz(hero->position, before);
        hero->position = point;
    }
}
