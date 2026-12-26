/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    s32 collision;
    u8 pad14[0x44 - 0x14];
    u16 moby_flags;
    u8 pad46[0x90 - 0x46];
    s32 f90;
} MobyClass;

typedef struct Moby Moby;
typedef struct Vars Vars;
struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[3];
    MobyClass *class;
    u8 pad28[0x34 - 0x28];
    u16 modeBits;
    u8 pad36[0x48 - 0x36];
    f32 animSpeed;
    u8 pad4C[0x54 - 0x4C];
    u8 anim;
    u8 animFlags;
    u8 pad56[0x69 - 0x56];
    u8 state_type;
    u16 stateTime;
    u8 pad6C[0x98 - 0x6C];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 id;
    u8 trigger;
    u8 padBF;
    vu0_q forward;
    u8 padD0[0xF8 - 0xD0];
    f32 yaw;
};

struct Vars {
    u8 pad000[0x50];
    s32 moveFlags;
    u8 pad054[0x83 - 0x54];
    u8 f83;
    u8 pad84;
    u8 f85;
    u8 pad086[0x170 - 0x86];
    vu0_q f170;
    u8 pad180[0x280 - 0x180];
    f32 health;
    s32 maxHealth;
    u8 damage[4];
    u8 pad28C[0x310 - 0x28C];
    vu0_q aim;
    Moby *target;
    u8 pad324[0x494 - 0x324];
    s32 beamA;
    u8 pad498[0x520 - 0x498];
    s32 beamB;
    u8 pad524[4];
    s32 shots;
    s32 f52C;
    vu0_q lead;
    s32 tauntCount;
    s32 talkTime;
    s32 path;
    s32 phase;
    s32 f550;
    u8 pad554[4];
    s32 f558;
};

typedef struct {
    u8 pad000[0x150];
    vu0_q velocity;
    u8 pad160[0x2DF4 - 0x160];
    Moby *vehicle;
    u8 pad2DF8[0x2E20 - 0x2DF8];
    f32 health;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Moby *moby;
} Player;

typedef struct {
    u8 pad00[0x30];
    vu0_q pos;
    u8 pad40[0x40];
} PathNode;

typedef struct {
    u8 pad00[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
    u8 pad4C[0x470 - 0x4C];
} ScreenEffect;

typedef struct {
    u8 pad000[0x170];
    u8 *images;
} EffectTextures;

typedef struct {
    u8 pad0[2];
    u8 image;
    u8 blend;
} Particle;

extern s32 game_state;
extern s32 D_L01_0021E8A4;
extern s32 coop_campaign_active_l01;
extern s32 D_00223E48;
extern s32 D_L01_00222B9C;
extern s32 D_L01_00222C50[2]; /* a quadword of zeros */
extern PathNode *level_cuboids_l01;
extern ScreenEffect cameras_short[];
extern EffectTextures particle_texture_table;
extern Player *D_L01_003660F8[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern s32 collision_hit_material(void);
extern void callback_list_append_pal(void *, void (*)(), void *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 message_request_pal(s16, s16, s16, s32, f32, f32, f32, f32);
extern void moby_delete_pal(Moby *);
extern f32 moby_compute_anim_time(Moby *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern s32 moby_add_anim_layer(Moby *, s32, s32, s32, f32, s32, s32);
extern void moby_fade_out_anim_layer(Moby *, s32, s32);
extern s32 rand_below_pal(s32);
extern f32 rand_range_signed_pal(f32, f32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void func_00474368(Moby *, u8, s32);
extern s32 moby_damage_sphere(Moby *, f32, vu0_q, s32, f32, f32, s32, s32, s32);
extern s32 moby_walk_to_pal(Moby *, vu0_q, f32);
extern void moby_motion_set_speed_params(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern s32 moby_motion_set_turn_rates(Moby *, f32, f32, f32);
extern Particle *particle_spawn_fading_ember(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void particle_spawn_ray(vu0_q *, vu0_q *, s32, f32);
extern void sound_stop_moby_voices(Moby *, s32);
extern vu0_q vector_random_components_in_range(f32, f32);
extern s32 anim_passed_frame_mp(Moby *, f32);
extern void ui_menu_enter_pending_page_level(s32, s32, s32);
extern void func_L00_0065B7A8(s32);
extern void moby_1c9e_spawn(Moby *, vu0_q *, f32, f32, s32, f32, f32, s32, s32, f32, s32, s32, s32);
extern void blast_projectile_spawn(Moby *, vu0_q *, vu0_q *, f32, s32);
extern void cannon_boss_shot_spawn(Moby *, Moby *, vu0_q, vu0_q, f32, f32);
extern void cannon_boss_init(Moby *);
extern void cannon_boss_pre_update(Moby *);
extern void cannon_boss_reset_if_destroyed(Moby *, s32);
extern void cannon_boss_update_animation(Moby *);
extern void cannon_boss_die(Moby *, s32);
extern void cannon_boss_smooth_aim_angle(Moby *);
extern void cannon_boss_draw_joint_glow();
extern s32 message_request_if_not_shown_pal(s32, s32, s32);
extern s32 ball_damage_pushed_at_joint(Moby *, f32, s32, s32, f32, f32, s32, s32, s32);
extern s32 moby_mover_turn_to_yaw(Moby *, f32);
extern s32 moby_mover_turn_to_point_pal(Moby *, vu0_q);
extern void moby_motion_move(Moby *, vu0_q, f32);

static inline void setAnim(Moby *moby, s32 anim, s32 blend, f32 frame)
{
    if (moby->anim != anim) {
        moby_set_anim(moby, anim, blend, frame);
    }
}

/* True only the first time it is asked in a state. */
static inline s32 firstFrame(Moby *moby)
{
    s32 first;

    if ((moby->trigger ^ 1) & 1) {
        moby->trigger |= 1;
        first = 1;
    } else {
        first = 0;
    }
    return first;
}

/* Vector helpers. They take the addresses of their operands, also of locals. */
static inline void addTo(vu0_q *d, const vu0_q *a, const vu0_q *b)
{
    *d = vu0_add_xyz(*a, *b);
}

static inline void scaleTo(vu0_q *d, const vu0_q *a, vu0_q factor)
{
    *d = vu0_scale_xyz(*a, factor);
}

static inline void setZ(vu0_q *v, vu0_q z)
{
    *v = vu0_set_z(*v, z);
}

static inline void lower(vu0_q *v, vu0_q down)
{
    *v = vu0_sub_z(*v, down);
}

static inline void raise(vu0_q *v, vu0_q up)
{
    *v = vu0_add_z(*v, up);
}

static inline void subTo(vu0_q *d, const vu0_q *a, const vu0_q *b)
{
    *d = vu0_sub_xyz(*a, *b);
}

static inline f32 lengthXy(const vu0_q *v)
{
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(*v, *v)), saved));
}

static inline f32 length(const vu0_q *v)
{
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(*v, *v), vu0_ones()), saved));
}

static inline f32 distanceXy(vu0_q a, vu0_q b)
{
    vu0_q d;

    subTo(&d, &a, &b);
    return lengthXy(&d);
}

static inline f32 distance(vu0_q a, vu0_q b)
{
    vu0_q d;

    subTo(&d, &a, &b);
    return length(&d);
}

/* How far the moby has to turn to face a point. */
static inline f32 turnTo(Moby *moby, vu0_q point)
{
    vu0_q pos = moby->pos;
    f32 toX = vec_x(point);
    f32 fromX = vec_x(pos);
    f32 toY = vec_y(point);
    f32 fromY = vec_y(pos);

    return angle_distance(moby->yaw, math_atan2_pal(toX - fromX, toY - fromY));
}

static inline void say(Vars *vars, s32 voice, s32 text)
{
    message_request_if_not_shown_pal(voice, text, 2);
    if (vars->talkTime < 0x4E3) vars->talkTime = 0x8CA;
}

static inline void taunt(Vars *vars, s32 count)
{
    if (--vars->tauntCount <= 0) {
        switch (rand_below_pal(2)) {
        case 0:
            message_request_pal(0x2AE3, 0x437, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
            break;
        case 1:
            message_request_pal(0x2AE9, 0x43D, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
            break;
        }
        vars->tauntCount = count;
    }
}

static inline void stopBeams(Moby *moby, Vars *vars)
{
    if (vars->beamA) {
        moby_fade_out_anim_layer(moby, vars->beamA, 8);
        vars->beamA = 0;
    }
    if (vars->beamB) {
        moby_fade_out_anim_layer(moby, vars->beamB, 8);
        vars->beamB = 0;
    }
}

/* A vector of a length in the direction of an angle. */
static inline vu0_q ahead(f32 angle, f32 length)
{
    f32 turn[2];
    s32 vf15;

    vu0_sin_cos(angle, turn, vf15);
    return vu0_pack(vu0_pair_floats(turn[1] * length, turn[0] * length), vu0_pair_const(0, 0));
}

/* The charge at a hand: a chance of one large flash, smaller ones at a jittered point and short streaks aimed back at the hand. */
#define FLASH(at, kind, color, size)                                                                                         \
    func_00493A18(at, (vu0_q *)D_L01_00222C50, 8, kind, color, (s32)func_00472F10(1.0f, -1.0f), size, 500.0f, 1.0f, 0.0f, 0.0f)

#define GLOW(color)                                                    \
    if (func_00472E40(2)) {                                            \
        part = FLASH(&hand, 6, color, size * 4.0f);                    \
        if (part) part->image = D_00298A58.images[1];              \
    }                                                                  \
    offset = func_L00_005EEBD0(0.0f, 0.01f);                           \
    addTo(&at, &hand, &offset);

#define FLARE()                                                        \
    part = FLASH(&at, 0x7F, 0x804020, size * 2.4f);                    \
    if (part) {                                                        \
        part->blend = func_00472E40(2) ? 0x48 : 0x44;                  \
        part->image = D_00298A58.images[0];                        \
    }

#define SPARK()                                                        \
    {                                                                  \
        vu0_q from, step;                                              \
                                                                       \
        func_00473078(&from, 0.25f, 1.25f);                            \
        {                                                              \
            vu0_q middle = hand;                                       \
            addTo(&from, &from, &middle);                              \
            subTo(&step, &middle, &from);                              \
        }                                                              \
        step = vu0_resize_at(&step, 0.09f);                            \
        func_00495728(&from, &step, 0xF, 1.0f);                        \
    }

/* Per-frame update of a guest character of the station: 25 states, from idle over the attacks to its end. */
void cannon_boss_update(Moby *moby)
{
    Vars *vars = moby->vars;
    vu0_q oldPos;
    s32 busy;
    s32 inFront;

    if (moby->state == 0) cannon_boss_init(moby);
    cannon_boss_pre_update(moby);
    if (game_state == 2) {
        moby->modeBits |= 0x41;
        moby->modeBits &= ~0x1000;
        moby->collision = 0;
        sound_stop_moby_voices(moby, 1);
        return;
    }
    moby->modeBits &= ~0x41;
    oldPos = moby->pos;
    moby->modeBits |= moby->class->moby_flags & 0x1000;
    moby->collision = moby->class->collision;
    switch (moby->state_type) {
    case 0:
        if (vars->target) {
            setAnim(moby, 0x10, 5, 0.0f);
            func_00474368(moby, 2, 1);
            ui_menu_enter_pending_page_level(0, 0x400, 1);
            func_L00_0065B7A8(0x75AF);
        }
        break;
    case 1:
        if (vars->target == NULL && moby->state != 25) {
            func_00474368(moby, 25, -1);
            if (moby->anim != 4 && moby->anim != 0) moby_set_anim(moby, 0, 8, 0.0f);
        }
        break;
    case 2:
        break;
    }

    switch (moby->state) {
    case 25: {
        f32 part;

        moby_mover_turn_to_yaw(moby, moby->yaw);
        vars->f85 = 2;
        if (vars->target) func_00474368(moby, 3, 1);
        if (D_L01_003660F8[0]->health <= 0.0f && vars->f558 == 0) {
            part = vars->health / (f32)vars->maxHealth;
            if (D_L01_0021E8A4 == 0 && coop_campaign_active_l01 == 1 && D_L01_003660F8[1]->health <= 0.0f) {
                setAnim(moby, 0x10, 5, 0.0f);
                if (part < 0.95f) D_00223E48++;
                vars->f558 = 1;
            } else if (D_L01_0021E8A4 != 0 || coop_campaign_active_l01 != 1) {
                setAnim(moby, 0x10, 5, 0.0f);
                if (part < 0.95f) D_00223E48++;
                vars->f558 = 1;
            }
        }
        break;
    }
    case 2:
        moby_mover_turn_to_yaw(moby, moby->yaw);
        if (moby->animFlags & 2) func_00474368(moby, 3, -1);
        break;
    case 3:
        moby_walk_to_pal(moby, vars->aim, 0.20000002f);
        inFront = 0;
        if (distanceXy(moby->pos, vars->target->pos) < 14.0f) {
            if (turnTo(moby, vars->aim) < 0.261799395f) inFront = 1;
        }
        if ((u8)inFront) {
            setAnim(moby, 0xD, 8, 0.0f);
            func_00474368(moby, 5, -1);
            vars->f85 = 2;
        }
        break;
    case 19:
        moby_walk_to_pal(moby, vars->aim, 0.20000002f);
        inFront = 0;
        if (distanceXy(moby->pos, vars->target->pos) < 14.0f) {
            if (turnTo(moby, vars->aim) < 0.436332315f) inFront = 1;
        }
        if ((u8)inFront) {
            setAnim(moby, 0x19, 7, 0.0f);
            func_00474368(moby, 20, -1);
            vars->f85 = 2;
        }
        break;
    case 20:
        vars->f85 = 2;
        if (firstFrame(moby)) say(vars, 0x2AE5, 0x439);
        moby_mover_turn_to_point_pal(moby, vars->aim);
        if (moby->animFlags & 2) {
            setAnim(moby, 0x22, 7, 0.0f);
            func_00474368(moby, 21, -1);
            moby->animFlags |= 0x10;
        }
        break;
    case 21: {
        f32 frame;
        Player *player;
        s32 i;

        vars->f85 = 2;
        busy = 0;
        frame = moby_compute_anim_time(moby);
        vars->f83 = 1;
        if (frame < 9.0f && frame > 5.0f) {
            moby->animSpeed = 0.5f;
        } else {
            moby->animSpeed = 1.0f;
        }
        if (anim_passed_frame_mp(moby, 1.0f)) {
            vars->lead = moby->forward;
            vars->lead = vu0_resize_at(&vars->lead, 1.4000001f);
        }
        if (frame < 5.0f) {
            busy = 1;
            qzero(&vars->f170);
            moby_mover_turn_to_point_pal(moby, vars->aim);
        }
        if (anim_passed_frame_mp(moby, 10.0f)) {
            f32 speed = distance(moby->pos, vars->target->pos) / 11.0f;

            vars->lead = vu0_resize_at(&vars->lead, speed);
            setZ(&vars->lead, vu0_const_x(0));
        }
        for (i = 0, player = D_L01_003660F8[0]; i < 10; i++, player = D_L01_003660F8[i]) {
            if (player != NULL && player->moby == vars->target) break;
        }
        if (player && player->vehicle && player->vehicle == moby) vars->f550 = 1;
        if (frame > 11.0f && frame < 18.0f && player->vehicle != moby) {
            vu0_q top, bottom;
            vu0_q at, high, step, up;

            moby_motion_move(moby, vars->lead, moby->yaw);
            busy = 1;
            at = vu0_resize_at(&moby->forward, 3.0f);
            addTo(&at, &at, &moby->pos);
            ball_damage_pushed_at_joint(moby, 1.25f, 4, 1, (f32)vars->damage[2], 2.0f, 0, 1, 0);
            up = vu0_const_x(0x3FC00000);
            moby_damage_sphere(moby, 2.15f, moby->pos, 1, (f32)vars->damage[2], 2.0f, 0, 1, 0);
            moby_damage_sphere(moby, 2.15f, at, 1, (f32)vars->damage[2], 2.0f, 0, 1, 0);
            high = vu0_add_z(at, up);
            moby_damage_sphere(moby, 2.15f, high, 1, (f32)vars->damage[2], 2.0f, 0, 1, 0);
            moby_damage_sphere(moby, 2.15f, vu0_add_z(high, up), 1, (f32)vars->damage[2], 2.0f, 0, 1, 0);
            step = vu0_resize_at(&vars->lead, 0.5f);
            addTo(&top, &moby->pos, &step);
            bottom = top;
            raise(&top, vu0_const_x(0x3F000000));
            lower(&bottom, vu0_const_x(0x40A00000));
            if (coll_test_line(&top, &bottom, 2, moby, 0)) {
                if (collision_hit_material() == 4) moby->pos = oldPos;
            }
        }
        if (!busy) {
            qzero(&vars->f170);
            moby_mover_turn_to_yaw(moby, moby->yaw);
        }
        if (moby->animFlags & 2) {
            qzero(&vars->f170);
            if ((moby->animFlags & 2) && distanceXy(moby->pos, vars->target->pos) < 12.0f) {
                func_00474368(moby, 13, -1);
                setAnim(moby, 0x1D, 5, 0.0f);
            } else {
                turnTo(moby, vars->aim);
                func_00474368(moby, 3, -1);
            }
            if (vars->f550) {
                vars->f550 = 0;
                func_00474368(moby, 8, -1);
                setAnim(moby, 5, 5, 4.0f);
            }
            vars->f83 = 0;
            moby->animFlags &= ~0x10;
        }
        break;
    }
    case 14:
        moby_mover_turn_to_yaw(moby, moby->yaw);
        vars->f85 = 2;
        if (moby->animFlags & 2) {
            func_00474368(moby, 15, -1);
            setAnim(moby, 0x24, 3, 0.0f);
        }
        break;
    case 15: {
        PathNode *node;

        vars->f85 = 2;
        node = &level_cuboids_l01[vars->path];
        moby_motion_set_speed_params(moby, 0.016000001f, 0.016000001f, 0.6f, 0.6f, 0.50000006f, 0.50000006f, 0.88000005f);
        moby_motion_set_turn_rates(moby, 0.0100530973f, 0.0100530973f, 0.50265485f);
        vars->moveFlags |= 1;
        moby_walk_to_pal(moby, node->pos, 0.6f);
        if (distanceXy(moby->pos, node->pos) < 2.0f) {
            func_00474368(moby, 16, -1);
            vars->moveFlags &= ~1;
        }
        break;
    }
    case 16:
        vars->f85 = 2;
        moby_mover_turn_to_point_pal(moby, vars->aim);
        if (turnTo(moby, vars->aim) < 0.261799395f) {
            func_00474368(moby, 17, -1);
            setAnim(moby, 0x25, 4, 0.0f);
            moby_motion_set_speed_params(moby, 0.008f, 0.008f, 0.10000001f, 0.20000002f, 0.080000006f, 0.080000006f, 0.22000001f);
            moby_motion_set_turn_rates(moby, 0.00572468f, 0.00572468f, 0.28623402f);
        }
        break;
    case 17:
        moby_mover_turn_to_yaw(moby, moby->yaw);
        vars->f85 = 2;
        if (moby->animFlags & 2) func_00474368(moby, 22, -1);
        break;
    case 22:
        moby_walk_to_pal(moby, vars->aim, 0.20000002f);
        if (turnTo(moby, vars->aim) < 0.261799395f) {
            func_00474368(moby, 9, -1);
            setAnim(moby, 0x11, 8, 0.0f);
            vars->f85 = 2;
        }
        break;
    case 13: {
        f32 frame;

        if (firstFrame(moby)) qzero_r(&vars->f170);
        vars->f85 = 2;
        if (firstFrame(moby)) say(vars, 0x2AEB, 0x43F);
        if (moby->animFlags & 2) {
            if (vars->phase) {
                func_00474368(moby, 9, -1);
                setAnim(moby, 0x11, 8, 0.0f);
            } else {
                func_00474368(moby, 3, -1);
            }
        }
        if (anim_passed_frame_mp(moby, 31.0f)) {
            vu0_q at;
            vu0_q offset; /* only x, y and z are set, as on the disc */

            moby_joint_world_position_pal(moby, 1, &at);
            offset = vu0_set_xyz(offset, ahead(moby->yaw, 0.5f));
            addTo(&at, &offset, &at);
            raise(&at, vu0_const_x(0x3FC00000));
            moby_1c9e_spawn(moby, &at, 8.0f, 4.5f, 0, 0.0f, 2.75f, 0x7F, 0x30, 1.4f, 100, 75, 0);
            moby_1c9e_spawn(moby, &at, 8.0f, 4.5f, 0, 0.0f, 2.75f, 0x7F, 0x30, 1.4f, 100, 75, 0);
            moby_1c9e_spawn(moby, &at, 8.0f, 4.5f, 0, 0.0f, 2.75f, 0x7F, 0x30, 1.4f, 100, 75, 0);
            moby_1c9e_spawn(moby, &at, 8.0f, 4.5f, 0, 0.0f, 2.75f, 0x7F, 0x30, 1.4f, 100, 75, 0);
            moby_1c9e_spawn(moby, &at, 8.0f, 4.5f, 0, 0.0f, 2.75f, 0x7F, 0x30, 1.4f, 100, 75, 0);
        }
        if (anim_passed_frame_mp(moby, 33.0f)) {
            vu0_q at;

            cameras_short[0].f40 = 0.1f;
            cameras_short[0].f48 = 75;
            cameras_short[0].f2C = 0;
            cameras_short[0].f20 = 0.2f;
            cameras_short[0].f28 = 50;
            cameras_short[0].f2C = 0;
            at = vu0_set_w(moby->pos, vu0_w_const(0x3F80));
            raise(&at, vu0_const_x(0x3F800000));
            moby_damage_sphere(moby, 9.0f, at, 1, (f32)vars->damage[3], 4.0f, 0, 1, 0);
        }
        frame = moby_compute_anim_time(moby);
        if (frame > 6.0f && frame < 30.0f) {
            moby_mover_turn_to_point_pal(moby, vars->aim);
        } else {
            moby_mover_turn_to_yaw(moby, moby->yaw);
        }
        break;
    }
    case 1:
        moby_mover_turn_to_yaw(moby, moby->yaw);
        break;
    case 5:
        moby_mover_turn_to_yaw(moby, moby->yaw);
        vars->f85 = 2;
        cannon_boss_smooth_aim_angle(moby);
        if (moby->stateTime >= 0x1A) {
            setAnim(moby, 0xE, 8, 0.0f);
            func_00474368(moby, 6, -1);
        }
        break;
    case 6: {
        Player *player;
        s32 i;
        vu0_q change, flat;

        if (firstFrame(moby)) {
            vars->f52C = 0;
            vars->lead = *(vu0_q *)D_L01_00222C50;
        }
        moby_mover_turn_to_yaw(moby, moby->yaw);
        vars->f85 = 2;
        cannon_boss_smooth_aim_angle(moby);
        if (moby->stateTime >= 0xA8 && (moby->animFlags & 2)) {
            setAnim(moby, 0x19, 7, 0.0f);
            func_00474368(moby, 20, -1);
            if (distanceXy(moby->pos, vars->target->pos) > 14.0f) func_00474368(moby, 19, -1);
            if (distanceXy(moby->pos, vars->target->pos) < 10.0f) {
                func_00474368(moby, 13, -1);
                setAnim(moby, 0x1D, 5, 0.0f);
            }
            moby->animFlags |= 0x10;
        }
        for (i = 0, player = D_L01_003660F8[0]; i < 10; i++, player = D_L01_003660F8[i]) {
            if (player != NULL && player->moby == vars->target) break;
        }
        flat = vu0_const_x(0);
        scaleTo(&change, &player->velocity, vu0_const_x(0x40200000));
        subTo(&change, &change, &vars->lead);
        scaleTo(&change, &change, vu0_const_x(0x3BF27BB3));
        addTo(&vars->lead, &vars->lead, &change);
        setZ(&vars->lead, flat);
        if (anim_passed_frame_mp(moby, 2.0f) || anim_passed_frame_mp(moby, 8.0f) || anim_passed_frame_mp(moby, 15.0f)
            || anim_passed_frame_mp(moby, 20.0f) || anim_passed_frame_mp(moby, 26.0f)) {
            vu0_q from, dir;
            f32 time;

            moby_joint_world_position_pal(moby, 3, &from);
            time = distance(vars->aim, from) / 1.0000001f;
            dir = vu0_sub_xyz(vu0_add_xyz(vars->aim, vu0_scale_xyz(vars->lead, vu0_float_x(time))), from);
            dir = vu0_resize_at(&dir, 1.0000001f);
            blast_projectile_spawn(moby, &dir, &from, (f32)vars->damage[0], 0);
        }
        if (player && player->vehicle && player->vehicle->id == 0xEA5) {
            func_00474368(moby, 7, -1);
            setAnim(moby, 4, 5, 4.0f);
        }
        break;
    }
    case 7:
        if (firstFrame(moby)) taunt(vars, 5);
        moby_mover_turn_to_yaw(moby, moby->yaw);
        vars->f85 = 2;
        if (moby->animFlags & 2) {
            setAnim(moby, 0x19, 7, 0.0f);
            func_00474368(moby, 20, -1);
            if (distanceXy(moby->pos, vars->target->pos) > 14.0f) func_00474368(moby, 19, -1);
        }
        break;
    case 8:
        if (firstFrame(moby)) taunt(vars, 3);
        moby_mover_turn_to_yaw(moby, moby->yaw);
        vars->f85 = 2;
        if (moby->animFlags & 2) {
            if (vars->phase) {
                func_00474368(moby, 9, -1);
                setAnim(moby, 0x11, 8, 0.0f);
            } else {
                func_00474368(moby, 3, -1);
                setAnim(moby, 0x15, 8, 0.0f);
            }
        }
        break;
    case 9:
        moby_mover_turn_to_yaw(moby, moby->yaw);
        vars->f85 = 2;
        cannon_boss_smooth_aim_angle(moby);
        if (moby->animFlags & 2) {
            func_00474368(moby, 10, -1);
            setAnim(moby, 0x12, 8, 0.0f);
            moby->animFlags &= ~0x10;
        }
        break;
    case 10: {
        vu0_q hand, at, offset;
        f32 size;
        s32 i, j;
        Particle *part;

        cannon_boss_smooth_aim_angle(moby);
        moby_mover_turn_to_point_pal(moby, vars->aim);
        if (firstFrame(moby)) {
            say(vars, 0x2AE4, 0x438);
            vars->beamA = moby_add_anim_layer(moby, moby->class->f90, 0x12, 4, 0.0f, 5, 0xFF);
            vars->beamB = moby_add_anim_layer(moby, moby->class->f90, 0x12, 4, 0.0f, 6, 0xFF);
        }
        if (moby->stateTime >= 0x26) {
            vars->f85 = 2;
            stopBeams(moby, vars);
            func_00474368(moby, 11, -1);
            setAnim(moby, 0x13, 8, 0.0f);
        }
        moby_joint_world_position_pal(moby, 3, &hand);
        size = 294000.0f;
        GLOW(0x804020)
        for (i = 1; i >= 0; i--) {
            FLARE()
        }
        for (j = 1; j >= 0; j--) SPARK()
        moby_joint_world_position_pal(moby, 4, &hand);
        GLOW(0x904020)
        for (i = 1; i >= 0; i--) {
            FLARE()
        }
        for (j = 1; j >= 0; j--) SPARK()
        break;
    }
    case 11:
        moby_mover_turn_to_yaw(moby, moby->yaw);
        vars->f85 = 2;
        cannon_boss_smooth_aim_angle(moby);
        if (anim_passed_frame_mp(moby, 12.0f)) {
            vu0_q from, dir;

            vars->shots++;
            moby_joint_world_position_pal(moby, 3, &from);
            subTo(&dir, &vars->aim, &from);
            dir = vu0_resize_at(&dir, 0.8000001f);
            cannon_boss_shot_spawn(moby, vars->target, from, dir, 0.0f, (f32)vars->damage[1]);
        }
        if (moby_compute_anim_time(moby) < 12.0f) {
            vu0_q hand, at, offset;
            f32 size;
            s32 i;
            Particle *part;

            moby_joint_world_position_pal(moby, 3, &hand);
            size = 294000.0f;
            GLOW(0x804020)
            for (i = 1; i >= 0; i--) {
                FLARE()
            }
            SPARK()
            moby_joint_world_position_pal(moby, 4, &hand);
            GLOW(0x804020)
            FLARE()
            SPARK()
        }
        if (moby->animFlags & 2) {
            if (vars->shots >= 4) {
                setAnim(moby, 0xD, 8, 0.0f);
                func_00474368(moby, 5, -1);
                vars->shots = 0;
                moby->animFlags &= ~0x10;
            } else if (distanceXy(moby->pos, vars->target->pos) < 10.0f) {
                vars->shots = 0;
                func_00474368(moby, 13, -1);
                setAnim(moby, 0x1D, 5, 0.0f);
                moby->animFlags &= ~0x10;
            }
        }
        break;
    case 18:
        moby_mover_turn_to_yaw(moby, moby->yaw);
        cannon_boss_smooth_aim_angle(moby);
        vars->f85 = 2;
        if (moby->animFlags & 2) func_00474368(moby, 3, -1);
        break;
    case 23:
        stopBeams(moby, vars);
        vars->f85 = 2;
        moby->animFlags |= 0x10;
        moby_mover_turn_to_point_pal(moby, vars->aim);
        if (moby->animFlags & 2) {
            cannon_boss_die(moby, 0);
            moby_delete_pal(moby);
            return;
        }
        break;
    }
    cannon_boss_reset_if_destroyed(moby, 1);
    cannon_boss_update_animation(moby);
    callback_list_append_pal(&D_L01_00222B9C, cannon_boss_draw_joint_glow, moby);
}
