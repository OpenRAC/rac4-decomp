/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x1AE0 - 0xB0];
    s32 view_mode;
    u8 pad1AE4[0x2CF0 - 0x1AE4];
    vu0_q view_camera_basis;
    u8 pad2D00[0x2EFC - 0x2D00];
    vu0_q *view_camera;
} Player;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    struct LauncherVars *vars;
    u8 padB0[8];
    struct Moby *parent;
} Moby;

typedef struct LauncherVars {
    u8 pad0[0x20];
    Moby *target;
    u8 pad24[0x1C];
    Player *player;
    f32 f44;
    u8 pad48[4];
    s32 rocket_kind;
    u8 pad50[0x54];
    s32 fA4;
} LauncherVars;

typedef struct {
    u8 pad0[0x30];
    s32 id;
    f32 angles[3];
    f32 direction[3];
} Shot;

typedef struct GuberObject {
    u8 pad0[0x14];
    struct {
        u8 pad0[0x10];
        Moby *(*f10)(struct GuberObject *);
    } *vtable;
} GuberObject;

extern s32 guber_uid_none;
extern s32 multiplayer_match_mode;
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern GuberObject *guber_find_by_id(s32);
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
static __inline__ s32 nearer(Moby *target, LauncherVars *vars) {
    s32 r = square_length(vu0_sub_xyz(target->position, *vars->player->view_camera)) < square_length(vu0_sub_xyz(vars->player->position, *vars->player->view_camera));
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
void rocket_launcher_fire(Moby *moby, Shot *shot, s32 no_target) {
    LauncherVars *vars = moby->vars;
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
    if (shot->id != guber_uid_none) {
        GuberObject *body = guber_find_by_id(shot->id);
        if (body != 0) {
            target = body->vtable->f10(body);
        }
        f = (s32)vec_y(angles);
    }
    if (target == 0) {
        target = vars->target;
    }
    speed = 0.5f;
    if (multiplayer_match_mode == 1 && vars->f44 >= 0.5f) {
        speed = vars->f44 - 0.3f;
    }
    if (vars->rocket_kind != 0) {
        target = no_target ? 0 : target;
    }
    if (target != 0 && vars->player->view_mode != 0 && nearer(target, vars)) {
        Player *player = vars->player;
        direction = vu0_sub_xyz(vu0_add_xyz(*player->view_camera, vu0_scale_xyz(player->view_camera_basis, vu0_const_x(0x42C80000))), position);
        vu0_normalize(&direction);
        speed = 0.0f;
        target = 0;
    }
    own(homing_rocket_fire(moby, &position, target, direction, vars->player, f, vars->rocket_kind, vec_z(angles), speed), moby, -1);
}
