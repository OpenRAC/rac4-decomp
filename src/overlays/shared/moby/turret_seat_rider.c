/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x278];
    struct Link *link;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    u8 pad000[0x20];
    vu0_q basis[4];
    u8 pad060[0xA0 - 0x60];
    vu0_q position;
    f32 angle[4];
    u8 pad0C0[0xE0 - 0xC0];
    vu0_q eye;
    vu0_q offset;
    u8 pad100[0x2EF0 - 0x100];
    Moby *moby;
} Player;

typedef struct Link {
    u8 pad000[0x2B8];
    Player *player;
} Link;

typedef struct {
    vu0_q *seat;
} Seat;

extern vu0_q turret_seat_offset[];
Seat turret_seat_offset_ptr = { turret_seat_offset };

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ void turn_in_place(vu0_q *v, const vu0_q *m) {
    vu0_q turned[1];
    turned[0] = vu0_turn4(*v, m);
    *v = turned[0];
}

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* Puts the player who rides on an object on its seat, turned like it, and finds the eye point above. */
void turret_seat_rider(Moby *turret) {
    Player *player = turret->vars->link->player;

    if (player != 0) {
        vu0_q up = join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F333333, 0));

        euler_basis(turret, turret->angle);
        player->position = vu0_turn_point(*turret_seat_offset_ptr.seat, turret->basis, turret->position);
        *(vu0_q *)player->angle = *(vu0_q *)turret->angle;
        player->moby->position = player->position;
        *(vu0_q *)player->moby->angle = *(vu0_q *)turret->angle;
        euler_basis(player->moby, turret->angle);
        player->offset = up;
        turn_in_place(&player->offset, player->basis);
        player->offset = vu0_add_xyz(player->offset, player->position);
        player->eye = player->offset;
    }
}
