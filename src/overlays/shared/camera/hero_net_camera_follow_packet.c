/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q position;
    vu0_q angle;
} Camera;

typedef struct {
    s32 samples[5];
    u32 kind;
} Packet;

typedef struct {
    u8 pad000[0xA99];
    u8 frame;
    u8 padA9A[0xAA4 - 0xA9A];
    s32 time;
    u8 padAA8;
    s8 delay;
    u8 waiting;
    u8 padAAB;
    Packet *packet;
} Net;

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
    u8 pad25D8[0x2CD0 - 0x25D8];
    vu0_q pivot;
    vu0_q angle;
    vu0_q basis[3];
    u8 pad2D20[0x2ECD - 0x2D20];
    u8 crouched;
    u8 pad2ECE[0x2EFC - 0x2ECE];
    Camera *camera;
    u8 pad2F00[0x2F28 - 0x2F00];
    Net *net;
} Player;

extern vu0_q angles_unpack_bytes(s32 *);
extern s32 game_frame_count;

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


/* Follows a remote player with his camera: takes the aim of the packet of this frame and puts the pivot above him, behind him in some modes. */
void hero_net_camera_follow_packet(Player *player) {
    Net *net = player->net;
    Packet *packet = 0;
    f32 height, back;

    if (net->packet != 0 && (net->waiting == 0 || game_frame_count - net->time >= net->delay)) {
        packet = net->packet;
    }
    if (packet != 0) {
        u8 frame = player->net->frame;

        if ((packet->kind & 0xC000000) != 0x4000000) {
            player->angle = angles_unpack_bytes(&packet->samples[frame]);
        }
        ((s32 *)&player->angle)[3] = 0;
        euler_basis(player, (f32 *)&player->angle);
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
        player->camera->angle = player->angle;
        player->camera->position = player->pivot;
    }
}
