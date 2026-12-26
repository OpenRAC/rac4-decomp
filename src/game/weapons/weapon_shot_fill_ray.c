/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

/* A point. */
typedef struct {
    vu0_q v;
} Point;

/* The eye of a player. */
typedef struct {
    vu0_q position;
    u8 pad010[0x380];
    vu0_q front;
} View;

/* A player. */
typedef struct {
    u8 pad0000[0x20];
    vu0_q front;
    u8 pad0030[0x180];
    f32 spread;
    u8 pad01B4[0x40C];
    vu0_q aim;
    u8 pad05D0[0x1380];
    vu0_q muzzle;
    u8 pad1960[0x10];
    vu0_q side;
    u8 pad1980[0x10];
    vu0_q up;
    u8 pad19A0[0x5C];
    s32 locked;
    u8 pad1A00[0x20];
    f32 lock;
    u8 pad1A24[0x5C];
    vu0_q target;
    u8 pad1A90[0x50];
    s32 control;
    u8 pad1AE4[0xAE8];
    s32 state;
    u8 pad25D0[0x90];
    u8 straight;
    u8 pad2661[0xC];
    u8 near_check;
    u8 pad266E[0x76];
    s32 weapons;
    u8 pad26E8[0x814];
    View *view;
} Player;

/* What a weapon keeps for itself. */
typedef struct {
    u8 pad00[0x30];
    s32 target;
    u8 pad34[0xC];
    Player *player;
} Vars;

/* A weapon. */
typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
    u8 padB0[0x20];
    vu0_q back;
} Moby;

/* The message about a shot. */
typedef struct {
    u8 pad0[2];
    u8 flags;
    u8 kind;
    u8 count;
    u8 pad5[3];
    s32 target;
    s32 time;
    f32 place[3];
    f32 way[3];
} Shot;

extern s32 object_id_none[2];
extern s32 is_online_game[2];

extern s32 weapon_get_omega_mod(s32, s32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 *moby_get_guber(s32);
extern f32 rand_range(f32, f32);

/* A random vector as wide as the player's spread. */
static __inline__ vu0_q spread_of(Vars *vars, f32 low, f32 high) {
    f32 x = rand_range(low, high) * vars->player->spread;
    f32 y = rand_range(low, high) * vars->player->spread;
    f32 z = rand_range(low, high) * vars->player->spread;

    return vu0_join(vu0_xy_mixed(x, y), vu0_z_float_q(z));
}

/* Moves a point a little to one side and down. */
static __inline__ void shift(vu0_q *place, vu0_q side, vu0_q up) {
    *place = vu0_add_xyz(*place, vu0_scale_xyz(side, vu0_const_x(0x3DCCCCCD)));
    *place = vu0_add_xyz(*place, vu0_scale_xyz(up, vu0_const_x(0xBE4CCCCD)));
}

/* Copies a vector. */
static __inline__ void set_to(vu0_q *out, vu0_q v) {
    *out = v;
}

/* The square of the distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(a, b);

    saved[0] = vu0_reduce_scheduled_xyz(vu0_mul(d, d), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* The dot product of two vectors. */
static __inline__ f32 dot_of(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    saved[0] = vu0_reduce_scheduled_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* Fills in where a shot starts and which way it goes: from the player's muzzle along its aim, or straight out of the
   weapon when no player holds it. */
void weapon_shot_fill_ray(Moby *moby, Shot *shot) {
    Vars *vars = moby->vars;
    s32 scale;
    register s32 none __asm__("$6") = -1; /* FAKEMATCH: a pin, as for other. */
    register u32 other __asm__("$7") = 8; /* FAKEMATCH: a pin; the disc keeps the two constants in $6 and $7 and leaves $4 to the kind, the allocator would hand out $4 and $5 first. */

    scale = 10;
    shot->time = object_id_none[0];
    shot->target = none;
    shot->flags |= 0x40;
    if (shot->kind == other) {
        Point place;

        shot->count += weapon_get_omega_mod(vars->player->weapons, 5) * scale;
        if (vars->player != 0 && vars->player->control == 2 && vars->player->state == 0x1D) {
            set_to(&place.v, vars->player->muzzle);
            shift(&place.v, vars->player->side, vars->player->up);
            if (vars->player->state == 0x1D) {
                shot->flags |= 0x80;
            }
        } else {
            moby_joint_world_position(moby, 0, &place.v);
        }
        vec_unpack(shot->place, place.v);
        if (vars->player != 0) {
        if (vars->player->straight != 0) {
            vec_unpack(shot->way, vu0_resize_copy(moby->back, -1.0f));
        } else if (vars->player->control != 0) {
            vu0_q target, way;

            if (vars->player->locked != 0) {
                s32 *guber = moby_get_guber(vars->target);

                if (guber != 0 && 1.0f <= vars->player->lock) {
                    shot->time = *guber;
                }
            }
            target = vars->player->target;
            if (vars->player->near_check != 0 && distance2(target, place.v) < 64.0f) {
                View *view = vars->player->view;

                target = vu0_add_xyz(view->position, vu0_scale_xyz(view->front, vu0_const_x(0x42C80000)));
            }
            way = vu0_sub_xyz(target, place.v);
            vu0_normalize(&way);
            if (dot_of(way, vars->player->aim) < 0.5f) {
                vec_unpack(shot->way, vars->player->aim);
            } else if (is_online_game[0] == 1) {
                f32 low = 0.5f, high = -0.5f;

                vec_unpack(shot->way, vu0_add_xyz(way, spread_of(vars, low, high)));
            } else {
                vec_unpack(shot->way, way);
            }
        } else {
            f32 low = 0.5f, high = -0.5f;
            vu0_q offset = spread_of(vars, low, high);

            vec_unpack(shot->way, vu0_add_xyz(vars->player->front, offset));
        }
        } else {
            vec_unpack(shot->way, vu0_scale_xyz(moby->back, vu0_const_x(0xBF800000)));
        }
    }
}
