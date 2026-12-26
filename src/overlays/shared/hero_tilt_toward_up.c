/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Hero {
    u8 _p0[0x20];
    vu0_q basis[4];
    vu0_q f60[3];
    u8 _p90[0xA0 - 0x90];
    vu0_q position;
    u8 _pB0[0x250 - 0xB0];
    vu0_q f250;
    u8 _p260[0x270 - 0x260];
    vu0_q down;
    u8 _p280[0x2CC - 0x280];
    f32 height_above_ground;
    u8 _p2D0[0x2FE - 0x2D0];
    s16 airborne_frames;
    u8 _p300[0x3D6 - 0x300];
    s16 f3D6;
    u8 _p3D8[0x1A60 - 0x3D8];
    vu0_q look_direction;
    u8 _p1A70[0x1AE0 - 0x1A70];
    s32 view_mode;
    u8 _p1AE4[0x25C4 - 0x1AE4];
    f32 time_scale;
    u8 _p25C8[0x2659 - 0x25C8];
    u8 gravity_mode;
} Hero;

extern f32 hero_motion_rate_scale;
extern void moby_align_to_up(Hero *, vu0_q *, vu0_q *, f32, f32, f32, vu0_q *);

/* Tilts the player toward a reference up vector and keeps the point above the feet in place. */
void hero_tilt_toward_up(Hero *p)
{
    vu0_q mtx[4];
    vu0_q newOff[1];
    vu0_q up[1];
    vu0_q oldOff;
    vu0_q k;
    f32 hi;
    vu0_q off;
    vu0_q way;
    f32 lo;
    u64 zero;

    zero = vu0_pair_const(0, 0);
    up[0] = vu0_join(zero, vu0_pair_const(0x3F800000, 0));
    k = vu0_join(zero, vu0_pair_const_q(0x3F4CCCCD, 0));
    hi = hero_motion_rate_scale * 0.035f * p->time_scale;
    way = k;
    off = vu0_turn4(way, p->basis);
    oldOff = newOff[0] = off;
    lo = hero_motion_rate_scale * 0.3f * p->time_scale;
    up[0] = p->f250;
    if (p->gravity_mode == 2) {
        up[0] = vu0_scale_xyz(p->down, vu0_const_x(0xBF800000));
    }
    if (p->gravity_mode == 1 && (p->airborne_frames < 10 || p->height_above_ground < 1.0f)) {
        up[0] = p->f250;
    }
    if (p->airborne_frames != 0 && p->f3D6 != 0) {
        lo = hero_motion_rate_scale * 0.001f * p->time_scale;
        hi = lo;
    }
    if (p->view_mode != 0) {
        p->look_direction = vu0_turn(p->look_direction, p->f60);
    }
    moby_align_to_up(p, up, mtx, hi, lo, 0.0f, 0);
    if (p->view_mode != 0) {
        p->look_direction = vu0_turn(p->look_direction, mtx);
    }
    if (p->gravity_mode == 1 && p->airborne_frames != 0) {
        off = vu0_turn4(k, mtx);
        newOff[0] = off;
        p->position = vu0_sub_xyz(p->position, off);
        way = oldOff;
        p->position = vu0_add_xyz(p->position, way);
    }
}
