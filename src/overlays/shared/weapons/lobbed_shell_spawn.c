/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 owner;
    s32 f10;
    f32 damage;
    f32 f18;
    f32 f1C;
    s32 f20;
    f32 f24;
    u8 pad28[8];
    vu0_q velocity;
    vu0_q f40;
    vu0_q points[0x20];
    u8 trail[0x50];
    u8 f2A0[0x20];
} LobbedShellPvars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x10];
    u8 f30;
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x76];
    LobbedShellPvars *vars;
    u8 padB0[8];
    void *parent;
};

typedef struct {
    u8 pad000[0x30C];
    s32 f30C;
} Player;

extern s32 draw_camera[1];
extern u8 homing_shot_trail_style[];
extern Moby *moby_spawn(s32, s32);
extern Player *func_0053CC88(void *);
extern void moby_joint_world_matrix(void *, s32, vu0_q *);
extern void func_00452CB8(void *, vu0_q, void *, void *, vu0_q *, s32, u8 *);
extern void moby_set_state(Moby *, s32, s32);
extern void sound_play_moby(s32, s32, Moby *);

static __inline__ void set_owner(s32 *id, void *owner) {
    Player *player = func_0053CC88(owner);

    if (player != 0) {
        *id = player->f30C;
    } else {
        *id = -1;
    }
}

/* Spawns a lobbed shell at a point of the owner's joint with its damage, velocity and trail.
   Returns the shell, or 0 when it cannot be created. */
Moby *lobbed_shell_spawn(void *owner, s32 field10, s32 joint, vu0_q *offset, vu0_q *velocity, s32 field08, s32 field04,
                        f32 field1C, f32 field18, f32 unused, f32 damage) {
    vu0_q matrix[4];
    vu0_q point[1];
    Moby *shell;
    LobbedShellPvars *vars;

    shell = moby_spawn(0x253F, 0x2C0);
    if (shell == 0) {
        return 0;
    }
    vars = shell->vars;
    shell->f30 = 0xFF;
    shell->mode_flags |= 1;
    shell->parent = owner;
    shell->f31 = 0;
    vars->f08 = field08;
    vars->f04 = field04;
    set_owner(&vars->owner, owner);
    vars->f18 = field18;
    vars->f1C = field1C;
    vars->f00 = 0;
    vars->velocity = *velocity;
    vars->f10 = field10;
    vars->f20 = 0;
    vars->f24 = -1.0f;
    moby_joint_world_matrix(owner, joint, matrix);
    shell->position = matrix[3];
    point[0] = vu0_turn4(*offset, matrix);
    vars->f40 = point[0];
    vars->damage = damage;
    func_00452CB8((void *)draw_camera, shell->position, vars->trail, homing_shot_trail_style, vars->points, 0x20, vars->f2A0);
    moby_set_state(shell, 1, -1);
    sound_play_moby(1, 0, shell);
    return shell;
}
