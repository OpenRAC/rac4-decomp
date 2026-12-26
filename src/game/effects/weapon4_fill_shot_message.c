/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad00[2];
    u8 flags, type, value;
    u8 pad05[7];
    s32 id;
    f32 position[3];
    f32 direction[3];
} Message;

typedef struct Player {
    u8 pad0[0x20];
    vu0_q f20;
    u8 pad30[0x70];
    vu0_q position;
    u8 padB0[0x19D0];
    vu0_q aim_point;
    u8 pad1A90[0x50];
    s32 view_mode;
    u8 pad1AE4[0xC00];
    u8 *inventory;
    u8 pad26E8[0x608];
    vu0_q view_camera_basis;
    u8 pad2D00[0x1FC];
    vu0_q *view_camera;
} Player;

typedef struct ShotVars {
    u8 pad0[0x20];
    void *target_moby;
    u8 pad24[4];
    s32 f28;
    u8 pad2C[0x14];
    Player *player;
    s32 f44;
} ShotVars;

typedef struct ShotMoby {
    u8 pad0[0xAC];
    ShotVars *vars;
} ShotMoby;

extern s32 object_id_none;
void moby_joint_world_position(ShotMoby *, s32, vu0_q *);
s32 weapon_get_omega_mod(u8 *, s32);
s32 moby_guber_uid(void *);
s32 func_00427278(void);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The squared distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q delta = vu0_sub_xyz(a, b);
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(delta, delta), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}


/* Fills a shot message: the direction from the muzzle to the aimed point, the weapon's level and the target's ID. */
void weapon4_fill_shot_message(ShotMoby *self, Message *out) {
    if (out->type == 8) {
        ShotVars *info = self->vars;
        vu0_q dir = info->player->f20;

        if (info->player->view_mode != 0) {
            vu0_q muzzle;
            vu0_q aim;

            moby_joint_world_position(self, 0, &muzzle);
            aim = info->player->aim_point;
            if (distance2(aim, info->player->position) < 150.0f) {
                vu0_q ahead = vu0_scale_xyz(info->player->view_camera_basis, vu0_const_x(0x42200000));

                aim = vu0_add_xyz(*info->player->view_camera, ahead);
            }
            dir = unit_of(vu0_sub_xyz(aim, muzzle));
        }
        vec_unpack(out->direction, dir);
        out->value += weapon_get_omega_mod(info->player->inventory, 4) * 10;
        if (info->target_moby != 0) {
            f32 owner;

            out->id = moby_guber_uid(info->target_moby);
            owner = func_00427278();
            vec_unpack(out->position, vu0_join(vu0_pair_mixed(info->f44, owner), vu0_load_z(info->f28)));
        } else {
            out->id = object_id_none;
        }
    }
}
