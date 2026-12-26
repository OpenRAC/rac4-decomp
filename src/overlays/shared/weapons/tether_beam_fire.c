/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;
typedef struct Guber Guber;

typedef struct {
    u8 pad0[0x50];
    u32 f50;
} Item;

typedef struct {
    u8 f;
} Flag;

typedef struct {
    s32 f0;
    Item *f4;
} HeroAimLink;

typedef struct {
    vu0_q f0, f10, f20;
    u8 pad30[0x1848 - 0x30];
    Moby *gun_target;
    u8 pad184C[0x25CC - 0x184C];
    s32 state;
    u8 pad25D0[0x266D - 0x25D0];
    u8 is_local;
    u8 pad266E[0x2F28 - 0x266E];
    HeroAimLink *net_player;
} Player;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8;
    u8 padA9[3];
    s32 fAC;
} BeamState;

typedef struct {
    s32 player_uid, target;
    u8 pad8[0xA];
    u8 f12, f13;
    u8 pad14[0x20];
    s32 *f34[4];
    u8 pad44[0xC];
    vu0_q f50;
} TetherBeamVars;

struct Moby {
    vu0_q bounding_sphere, position;
    u8 pad20[0xAC - 0x20];
    TetherBeamVars *pvars;
    u8 padB0[0xC];
    s16 class_id;
};

typedef struct {
    u8 pad0[0x10];
    Moby *(*f10)(Guber *);
} Methods;

struct Guber {
    u32 f0;
    u8 pad4[0x10];
    Methods *f14;
};

typedef struct {
    u8 pad0[0xC];
    s32 (*fC)(Moby *);
    s32 f10;
    s32 (*f14)(Moby *);
} Hook;

extern u32 net_id_scramble_key;
extern s32 guber_uid_type_shift;
extern s32 guber_uid_type_mask;
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern Guber *guber_find_by_id(u32);
extern Player *player_get(s32);
extern void tether_beam_throw_spark(Moby *, vu0_q);
extern void tether_beam_update_strands(Moby *, Moby *, vu0_q);
extern void tether_beam_aim_at_target(Hook *, Moby *, Moby *, vu0_q);
extern Moby *tether_beam_find_target(Moby *, vu0_q, vu0_q);
extern s32 sound_voice_is_active(s32, Moby *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Points a beam at its target and hits it, or lets the beam fade when there is none. */
void tether_beam_fire(Moby *moby, Moby *target, vu0_q pos, vu0_q reach) {
    TetherBeamVars *vars = moby->pvars;
    Player *player;
    vu0_q end;
    s32 hit;

    player = vars->player_uid != -1 ? player_get(vars->player_uid) : NULL;
    hit = 0;
    end = pos;
    end = vu0_add_xyz(end, reach);
    if (sound_voice_is_active(0, moby) == 0) {
        sound_play_moby(0, 4, moby);
    }
    if (player == NULL || player->is_local != 0) {
        if (target == NULL) {
            target = tether_beam_find_target(moby, pos, end);
        }
        if (player != NULL && target != NULL) {
            player->gun_target = target;
        }
    } else {
        Flag holds;

        holds.f = 0;

        if (player->state != 0x9B && player->net_player != NULL) {
            holds.f = player->net_player->f4 != NULL;
        }
        if (holds.f) {
        Guber *body = guber_find_by_id(player->net_player->f4->f50 ^ net_id_scramble_key);

        if (body != NULL && ((body->f0 & guber_uid_type_mask) >> guber_uid_type_shift) == 6 && body->f14->f10(body) != NULL &&
            body->f14->f10(body)->class_id == 0x253A) {
            target = body->f14->f10(body);
        }
        }
    }
    if (target != NULL) {
        Hook *hook = class_vtable_get(target->class_id, 0xC, 0x28);

        if (hook != NULL) {
            Flag can;

            can.f = 0;

            if (hook->fC(target) == 0) {
                can.f = hook->f14(target) == 0;
            }
            if (can.f) {
                if (player == NULL || 0.0f <= dot(unit_of(vu0_sub_xyz(target->position, pos)), player->f20)) {
                    tether_beam_aim_at_target(hook, moby, target, pos);
                    hit = 1;
                } else {
                    vars->target = 0;
                }
            } else {
                vars->target = 0;
            }
        }
    }
    if (hit == 0) {
        s32 i;

        if (vars != NULL && vars->f12 != 0) {
            qzero_f4(&vars->f50);
            vars->target = 0;
            vars->f12 = 0;
            vars->f13 = 0;
        }
        for (i = 0; i < 4; i++) {
            BeamState *beam = (BeamState *)((u8 *)vars + i * 0x80);

            beam->fAC = *vars->f34[i] - 3;
            beam->fA8 = 1;
        }
        tether_beam_update_strands(moby, NULL, pos);
        tether_beam_throw_spark(moby, pos);
    }
}
