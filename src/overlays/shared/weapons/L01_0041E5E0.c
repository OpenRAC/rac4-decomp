/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x1AE0 - 0xB0];
    s32 f1AE0;
    u8 pad1AE4[0x2CF0 - 0x1AE4];
    vu0_q f2CF0;
    u8 pad2D00[0x2EFC - 0x2D00];
    vu0_q *f2EFC;
} Player;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    struct Vars *vars;
    u8 padB0[8];
    struct Moby *parent;
} Moby;

typedef struct Vars {
    u8 pad0[0x20];
    Moby *target;
    u8 pad24[0x1C];
    Player *player;
    f32 f44;
    u8 pad48[4];
    s32 f4C;
    u8 pad50[0x54];
    s32 fA4;
} Vars;

typedef struct {
    u8 pad0[0x30];
    s32 id;
    f32 angles[3];
    f32 direction[3];
} Shot;

typedef struct Body {
    u8 pad0[0x14];
    struct {
        u8 pad0[0x10];
        Moby *(*f10)(struct Body *);
    } *f14;
} Body;

extern s32 D_00220630;
extern s32 D_0021E824;
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern Body *guber_find_by_id(s32);
extern Moby *homing_rocket_fire(Moby *, vu0_q *, Moby *, vu0_q, Player *, s32, s32, f32, f32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The squared length of the x, y and z lanes. */
static __inline__ f32 square_length(vu0_q v) {
    vu0_q saved[1];
    vu0_q product = vu0_square(v);
    vu0_q sum = vu0_reduce_xyz(product, vu0_ones());
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Whether a point is nearer to the player's camera than the player is. */
static __inline__ s32 nearer(Moby *target, Vars *vars) {
    s32 r = square_length(vu0_sub_xyz(target->position, *vars->player->f2EFC)) < square_length(vu0_sub_xyz(vars->player->fA0, *vars->player->f2EFC));
    return r & 0xFF;
}

/* Marks a shot as the moby's own. */
static __inline__ void own(Moby *fired, Moby *moby, s32 link) {
    if (fired != 0) {
        fired->parent = moby;
        fired->vars->fA4 = link;
    }
}

/* Fires a shot from the moby along the given direction, or from the camera when the target is nearer than the player. */
void func_L01_0041E5E0(Moby *moby, Shot *shot, s32 no_target) {
    Vars *vars = moby->vars;
    Moby *target;
    vu0_q position;
    vu0_q direction;
    vu0_q angles;
    s32 f;
    f32 speed;

    moby_joint_world_position(moby, 0, &position);
    target = 0;
    f = -1;
    {
        u32 v = (u32)shot->direction;
        direction = join(vu0_load_pair(*(f32 *)v, *(f32 *)(v + 4)), vu0_load_pair(*(f32 *)(v + 8), 0));
    }
    {
        u32 v = (u32)shot->angles;
        angles = join(vu0_load_pair(*(f32 *)v, *(f32 *)(v + 4)), vu0_load_pair(*(f32 *)(v + 8), 0));
    }
    if (shot->id != D_00220630) {
        Body *body = guber_find_by_id(shot->id);
        if (body != 0) {
            target = body->f14->f10(body);
        }
        f = (s32)vec_y(angles);
    }
    if (target == 0) {
        target = vars->target;
    }
    speed = 0.5f;
    if (D_0021E824 == 1 && vars->f44 >= 0.5f) {
        speed = vars->f44 - 0.3f;
    }
    if (vars->f4C != 0) {
        target = no_target ? 0 : target;
    }
    if (target != 0 && vars->player->f1AE0 != 0 && nearer(target, vars)) {
        Player *player = vars->player;
        direction = vu0_sub_xyz(vu0_add_xyz(*player->f2EFC, vu0_scale_xyz(player->f2CF0, vu0_const_x(0x42C80000))), position);
        vu0_normalize(&direction);
        speed = 0.0f;
        target = 0;
    }
    own(homing_rocket_fire(moby, &position, target, direction, vars->player, f, vars->f4C, vec_z(angles), speed), moby, -1);
}
