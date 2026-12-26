/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x86];
    s16 cls;
} Class;

typedef struct {
    vu0_q position;
    vu0_q angle;
    u8 pad20[0x50 - 0x20];
    Class *type;
} Camera;

typedef struct {
    u8 pad000[0x568];
    s32 delay;
} Remote;

typedef struct Player {
    u8 pad0000[0x40];
    vu0_q up;
    u8 pad0050[0xA0 - 0x50];
    vu0_q position;
    u8 pad00B0[0x1AE0 - 0xB0];
    u32 mode;
    u8 pad1AE4[0x25CC - 0x1AE4];
    s32 state;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 state_type;
    u8 pad25D8[0x2CA8 - 0x25D8];
    s32 samples[8];
    s32 index;
    s32 count;
    vu0_q pivot;
    vu0_q angle;
    vu0_q basis[3];
    u8 pad2D20[0x2ECD - 0x2D20];
    u8 crouched;
    u8 pad2ECE[0x2EFC - 0x2ECE];
    Camera *camera;
    Remote *remote;
} Player;

extern vu0_q angles_unpack_bytes(s32 *);

/* Builds the three axis rows of a rotation from three Euler angles. */
static __inline__ void euler_basis(Player *player, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    player->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    player->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    player->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}


/* Follows a remote player with his camera: takes the delayed sample of his aim and puts the pivot above him, behind him in some modes. */
void hero_net_camera_pivot_delayed(Player *player) {
    f32 height, back;
    s32 delay, age, index;

    if (player->camera->type->cls != 0x21) {
        delay = player->remote->delay - 7;
        age = player->index - delay;
        index = age % 8;
        if (index > player->count - 1) {
            index = 0;
        }
        if (player->mode < 2) {
            height = 2.0f;
            back = -3.0f;
        } else {
            if (((player->state == 4 || player->state == 0x15) && player->mode == 2) || player->crouched) {
                height = 0.6f;
            } else {
                height = 1.15f;
            }
            if (player->state_type == 3) {
                height = 1.75f;
            }
            back = 0.0f;
        }
        player->pivot = vu0_resize_copy(player->up, height);
        player->pivot = vu0_add_xyz(player->pivot, player->position);
        if (back != 0.0f) {
            vu0_q offset = vu0_resize_copy(player->basis[0], back);
            player->pivot = vu0_add_xyz(player->pivot, offset);
        }
        player->angle = angles_unpack_bytes(&player->samples[index]);
        ((s32 *)&player->angle)[3] = 0;
        euler_basis(player, (f32 *)&player->angle);
    }
}
