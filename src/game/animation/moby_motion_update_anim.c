/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 has_start_frame;
    u8 start_frame;
} AnimStart;

typedef struct {
    u8 f0;
    u8 pad1[4];
    u8 f5;
    u8 rank;
    u8 pad7;
    s32 flags;
    f32 travel_speed;
    f32 f10;
} AnimTraits;

typedef struct {
    AnimStart *start;
    AnimTraits *traits;
} AnimInfo;

typedef struct {
    u8 pad0[0x10];
    u8 frame_count;
    u8 pad11[7];
    AnimInfo *info;
} AnimSequence;

typedef struct {
    u8 pad0[0x24];
    f32 scale;
    u8 pad28[0x20];
    AnimSequence *sequences[1];
} Class;

typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
} Player;

typedef struct {
    u8 pad0[0x24];
    Class *class_data;
    u8 pad28[0x31 - 0x28];
    u8 f31;
    u8 pad32[0x44 - 0x32];
    f32 anim_frame;
    f32 anim_speed;
    u8 pad4C[4];
    Player *anim_layers;
    u8 anim_id;
    u8 anim_flags;
    u8 pad56[0x70 - 0x56];
    f32 scale;
    u8 pad74[0xC0 - 0x74];
    vu0_q fC0;
    vu0_q fD0;
} Moby;

typedef struct {
    s32 f0;
    s32 flags;
    u8 pad8[4];
    s32 fC;
    u8 pad10[0x20];
    u8 f30;
    u8 f31;
    u8 f32;
    u8 f33;
    u8 blend_frames;
    u8 f35;
    u8 pad36[0x5C - 0x36];
    Moby *leader;
    u8 pad60[8];
    f32 start_frame;
    u8 pad6C[0xB8 - 0x6C];
    f32 min_speed;
    u8 padBC[4];
    f32 turn_threshold;
    u8 padC4[0xD0 - 0xC4];
    f32 fD0;
    f32 fD4;
    f32 turn_rate;
    u8 padDC[0xF4 - 0xDC];
    s32 fF4;
    u8 padF8[0x104 - 0xF8];
    f32 f104;
    u8 pad108[8];
    f32 f110;
    f32 f114;
    u8 pad118[8];
    vu0_q velocity;
} MotionContext;

extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 fast_fmod(f32, f32);
extern s32 rand_below(s32);
extern f32 moby_compute_anim_time(Moby *);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern s32 moby_motion_pick_anim_by_masks(Moby *, MotionContext *, s32, s32, f32, f32);

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_dot_xyz(a, b);
    return vu0_read_x(saved[0]);
}

static __inline__ s32 faces_on(MotionContext *data, s32 level, f32 gap) {
    s32 on = 0;

    if (level == 0 || length_xy(data->velocity) <= 0.0f || gap < 1.2217305f) {
        on = 1;
    }
    return on;
}

static __inline__ s32 side_of(Moby *moby, MotionContext *data, s32 level, f32 gap) {
    if ((u8)faces_on(data, level, gap)) {
        return 0;
    }
    if (gap < 2.3561945f) {
        return 0.0f < dot(moby->fD0, data->velocity) ? 2 : 3;
    }
    return 1;
}

static __inline__ f32 facing(Moby *moby, MotionContext *data) {
    if (data->leader != 0 && moby != data->leader) {
        return data->fD0;
    }
    return data->f114;
}

static __inline__ f32 same_part(f32 at, f32 from, f32 to) {
    f32 part = at / from;

    return fast_fmod(part * to, to);
}

/* Chooses the animation that suits a creature's movement, starts it with the right blend when it is a new one
 * and sets its rate; what the creature is held by or holds follows. Returns the animation's index, or -1. */
s32 moby_motion_update_anim(Moby *moby, MotionContext *motion, Moby *leader)
{
    f32 speed;
    f32 pace;
    f32 turn;
    f32 rate;
    f32 gap;
    f32 heading;
    s32 level;
    s32 best;
    AnimTraits *traits;

    if (motion == 0) {
        return -1;
    }
    speed = length_xy(motion->velocity);
    pace = speed;
    if (!(motion->flags & 0x200)) {
        pace = fmax_asm(speed, motion->min_speed);
    }
    if (pace < 0.0016666668f || (motion->f30 == 0 && !(motion->flags & 0x10000)) || speed < 0.00016666667f) {
        pace = 0.0f;
    }
    turn = motion->turn_rate;
    if (fabs_asm(turn) < motion->turn_threshold || motion->f30 == 0) {
        turn = 0.0f;
    }
    level = 0;
    if (!(motion->flags & 0x1000)) {
        level = 0.0f < pace;
        if (motion->f30 != 0 && motion->fF4 >= 8) {
            level = 2;
        }
    }
    heading = math_atan2(vec_x(motion->velocity), vec_y(motion->velocity));
    gap = angle_distance(facing(moby, motion), heading);
    best = moby_motion_pick_anim_by_masks(moby, motion, level, side_of(moby, motion, level, gap), pace, turn);
    if ((u32)best >= 0xFF) {
        return -1;
    }
    traits = moby->class_data->sequences[best]->info->traits;
    if (traits == 0) {
        return -1;
    }
    if (best != moby->anim_id) {
        AnimTraits *old = moby->class_data->sequences[moby->anim_id]->info->traits;
        f32 frame = 0.0f;
        s32 blend = motion->blend_frames;
        s32 mark = 0;
        AnimStart *start;

        motion->flags &= ~0x30;
        if (traits->flags & 1) {
            frame = rand_below(moby->class_data->sequences[best]->frame_count);
        }
        if (traits->flags & 8) {
            blend = 0;
        }
        if (moby->f31 == 0) {
            blend = 0;
        }
        start = moby->class_data->sequences[best]->info->start;
        if (start != 0 && start->has_start_frame != 0) {
            frame = start->start_frame;
        }
        if (traits->flags & 0x20) {
            if (motion->leader == moby) {
                AnimTraits *other = leader->class_data->sequences[leader->anim_id]->info->traits;

                if (other != 0 && (other->flags & 0x20)) {
                    f32 at = moby_compute_anim_time(leader);

                    frame = same_part(at, leader->class_data->sequences[leader->anim_id]->frame_count, moby->class_data->sequences[best]->frame_count);
                    if (leader != 0 && leader->anim_layers != 0) {
                        blend = 1.0f / leader->anim_layers->f1C;
                    }
                }
            } else if (old != 0 && (old->flags & 0x20)) {
                frame = same_part(moby->anim_frame + 1.0f, moby->class_data->sequences[moby->anim_id]->frame_count, moby->class_data->sequences[best]->frame_count);
            } else if (turn < 0.0f) {
                frame = (moby->class_data->sequences[best]->frame_count >> 1) + (moby->class_data->sequences[best]->frame_count + 1) * 0.125f;
            } else {
                frame = (moby->class_data->sequences[best]->frame_count + 1) * 0.125f;
            }
        }
        if (traits->f5 != 0 && 0.0f < motion->start_frame) {
            frame = motion->start_frame;
            motion->start_frame = 0.0f;
        }
        if (traits->rank >= 2 || (traits->f5 != 0 && !(traits->flags & 4))) {
            mark = 0x10;
        }
        motion->f35 = motion->f35 < blend ? blend : motion->f35;
        moby_set_anim(moby, best, blend, frame);
        moby->anim_flags |= mark;
    }
    if (motion->f32 == 0) {
        if (!(traits->flags & 0x10) && traits->f0 != 0) {
            if (traits->travel_speed != 0.0f) {
                if (speed != 0.0f) {
                    rate = speed / (traits->travel_speed * (moby->scale / moby->class_data->scale));
                } else {
                    rate = fabs_asm(turn) * motion->f110 / (traits->travel_speed * (moby->scale / moby->class_data->scale));
                }
            } else if (traits->f10 != 0.0f) {
                rate = fabs_asm(turn / traits->f10);
            } else {
                rate = motion->f104;
            }
        } else {
            rate = motion->f104;
        }
        rate = rate > 10.0f ? 10.0f : rate;
        rate = rate < 0.0f ? 0.0f : rate;
        moby->anim_speed = rate;
    }
    if (motion->leader != 0 && motion->leader != moby) {
        moby_motion_update_anim(motion->leader, motion, moby);
    }
    motion->fC = 0;
    return moby->anim_id;
}
