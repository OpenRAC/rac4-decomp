/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct Player Player;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Player *, s32, s32, s32, s32);
    u8 pad40[0xC];
    s32 (*f4C)(Player *);
} PlayerTable;

struct Player {
    u8 pad0[0x14];
    PlayerTable *table;
    u8 pad18[0x25CC - 0x18];
    s32 f25CC;
    u8 pad25D0[0x265A - 0x25D0];
    u8 f265A;
    u8 pad265B[0x266D - 0x265B];
    u8 f266D;
    u8 pad266E[0x26E4 - 0x266E];
    s32 f26E4;
    u8 pad26E8[0x2E20 - 0x26E8];
    f32 f2E20;
    u8 pad2E24[0x2F00 - 0x2E24];
    s32 f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 f2F10;
    s32 f2F14;
};

typedef struct {
    u8 pad0[0x40];
    Player *player;
    u8 f44;
    u8 f45;
    u8 f46;
    u8 pad47;
    Moby *f48;
    s32 f4C;
    s32 f50;
    u8 pad54[0xC];
    vu0_q f60;
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    s32 f80;
    f32 f84;
    s16 f88;
    s16 f8A;
    f32 f8C;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x27];
    s32 f48;
    u8 pad4C[9];
    u8 f55;
    u8 pad56[0xA8 - 0x56];
    void (*fA8)(Moby *);
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
};

typedef struct {
    f32 f0[3];
    s32 fC;
} Reach;

typedef struct {
    u8 pad0[0x28];
    u8 f28;
    u8 pad29[7];
    s32 f30;
    u8 pad34[0xC];
    f32 f40[3];
    s32 f4C;
} Shot;

typedef struct {
    u8 pad0[0x10];
    s32 (*f10)(void *);
} BodyTable;

typedef struct {
    u8 pad0[0x14];
    BodyTable *table;
} Body;

typedef struct {
    u8 pad0[0x210];
    u16 f210[1][9];
} Totals;

extern u8 D_00220641;
extern u8 D_00220648[4];
extern s32 D_00220630;
extern s32 D_0021E824;
extern s32 draw_callbacks;
extern Totals D_0038EAC0;

extern void func_00438F58(s32, s32);
extern void callback_list_append(void *, void (*)(void *), void *);
extern s32 timer_tick(s32 *);
extern s32 timer_tick_short(s16 *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void moby_set_anim_flags(Moby *, s32, s32, s32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void func_004EE000(s32);
extern void func_004EE150(void);
extern Body *guber_find_by_id(s32);
extern s32 func_005229A0(Player *, s32, s32, s32);
extern s32 func_005229E0(Player *, s32, s32, Shot *);
extern s32 func_00546940(s32);
extern s32 weapon_get_level(s32, s32);
extern void omega_mod_unlock(s32, s32, s32, s32);
extern s32 omega_mod_allows_weapon(s32, s32);
extern s32 func_0054A7E0(s32, s32);
extern s32 func_L00_006231E8(s32);
extern s32 func_L00_006CB920(Player *, s32);
extern void func_L01_00406450(Player *, Reach *);
extern void func_L01_004068C0(Moby *, vu0_q *);
extern void func_L01_00406AA8(Moby *, vu0_q *);
extern void func_L01_00407B80(Moby *);
extern void func_L01_00407B90(Moby *);
extern void func_L01_00407BC0(Moby *, Player *, vu0_q);
extern void func_L01_00407E30(Moby *, Player *, Reach *, vu0_q *);
extern void func_L01_00407EC8(Moby *);
extern void func_L01_00408008(Moby *, Player *);
extern void func_L01_00408090(Moby *, Player *, Reach *);
extern void shock_cannon_muzzle_effects_spawn(Moby *, vu0_q *);
extern void func_L01_00408EC0(void *);
extern void func_L01_00463428(vu0_q, vu0_q, s32, f32, f32);
extern Moby *func_L01_00475BB8(Moby *, s32);

/* Multiplies a vector by a factor. */
static __inline__ void scale(vu0_q *v, f32 factor) {
    *v = vu0_scale_xyz(*v, vu0_float_x(factor));
}

/* The kind of the player or object with an id, 0 for none. */
static __inline__ s32 kind_of(s32 id) {
    Body *body = guber_find_by_id(id);

    if (body != NULL) {
        return body->table->f10(body);
    }
    return 0;
}

/* Ends the effect that the weapon keeps running. */
static __inline__ void stop(Vars *vars, s32 owner) {
    if (vars->f50 >= 0) {
        func_00438F58(vars->f50, owner);
        vars->f50 = -1;
    }
}

/* Whether a use of the weapon was no shot, or a shot with nothing held. */
static __inline__ u8 is_over(s32 use, u8 held) {
    struct { u8 set; } over;

    over.set = 0;
    if (use != 8 || held == 0) {
        over.set = 1;
    }
    return over.set;
}

/* Updates a held weapon: keeps it with its player, shoots it when the player uses it, and queues it for drawing while its
 * flash lasts. */
void func_L01_00408260(Moby *moby) {
    Reach reach;
    union {
        Shot shot;
        vu0_q frame[3];
    } room;
    vu0_q frame[3];
    vu0_q position;
    Vars *vars = moby->vars;
    Player *player;
    s32 level;

    func_L01_00407B80(moby);
    position = moby->position;
    moby_joint_world_position(moby, 0, &position);
    if (moby->state == 0) {
        func_L01_00407B90(moby);
        moby_set_state(moby, 1, -1);
    }
    player = moby->vars->player;
    if (player == NULL || player->f26E4 == 0) {
        return;
    }
    if (player->f25CC == 1) {
        player->table->f3C(player, 29, 1, 0, 1);
    }
    level = weapon_get_level(player->f26E4, 3);
    if (level >= 0x62) {
        vars->f46 = 2;
    } else if (level >= 9) {
        vars->f46 = 1;
    }
    if (D_00220641 != 0 && player != NULL && player->f266D == 0 && func_005229A0(player, 0, 1, 0) == 0 &&
        func_L00_006CB920(player, 0) == 0 && moby->state != 2) {
        D_00220648[3] = 1;
        return;
    }
    if (moby->f55 & 2) {
        if (D_0021E824 != 1) {
            moby_set_anim_flags(moby, 1, 2, 0, 0.0f);
        } else {
            moby->f48 = 0;
        }
    }
    func_L01_00406450(player, &reach);
    func_L01_00408008(moby, player);
    if (player->f266D != 0 && player->f2E20 > 0.0f && player->f25CC != 23 && player->f25CC != 24 && player->f25CC != 25 &&
        player->f25CC != 26 && func_L00_006231E8(player->table->f4C(player)) == 0) {
        func_L01_00408090(moby, player, &reach);
    }
    switch (moby->state) {
    case 1: {
        s32 use = func_005229E0(player, 0, 1, &room.shot);

        if (use == 8) {
            vu0_q place, barrel, up, out;
            Moby *shell;

            D_0038EAC0.f210[player->f2F10][func_00546940(3)]++;
            if (player->f266D == 0) {
                vu0_q xy = vu0_load_pair(room.shot.f40[0], room.shot.f40[1]);
                vu0_q zw = vu0_load_pair(room.shot.f40[2], 0.0f);

                vars->f60 = vu0_join(xy, zw);
            }
            func_L01_00407BC0(moby, player, position);
            func_L01_004068C0(moby, frame);
            vars->f45 = 0;
            vars->f44 = 0;
            shell = vars->f48 = func_L01_00475BB8(moby, vars->f46);
            if (shell != NULL && shell->fA8 != NULL) {
                shell->fA8(shell);
            }
            if (D_0021E824 == 1 && player->f266D == 0) {
                u8 tens = room.shot.f28 / 10;

                if (tens != 0 && func_0054A7E0(player->f26E4, 3) != tens && omega_mod_allows_weapon(3, tens) != 0) {
                    omega_mod_unlock(player->f26E4, tens, -1, 3);
                }
            }
            vars->f4C = 0;
            if (room.shot.f30 != D_00220630) {
                vars->f4C = kind_of(room.shot.f30);
            }
            sound_play_moby(0, 0, moby);
            vars->f88 = 3;
            vars->f8A = 9;
            vars->f70 = 0.33333334f;
            vars->f74 = 0.11111111f;
            vars->f78 = rand_angle();
            vars->f7C = rand_angle();
            vars->f80 = 4;
            vars->f84 = 0.25f;
            vars->f8C = rand_angle();
            place = moby->position;
            moby_joint_world_position(moby, 0, &place);
            shock_cannon_muzzle_effects_spawn(moby, &place);
            func_L01_00406AA8(moby, frame);
            moby_joint_world_position(moby, 2, &barrel);
            up = moby->basis[2];
            scale(&up, rand_range(3.75f, 6.25f) * 0.016666667f);
            out = moby->basis[0];
            scale(&out, rand_range(4.5f, 7.5f) * 0.016666667f);
            func_L01_00463428(barrel, vu0_add_xyz(up, out), 100, 30.0f, 2.5f);
            moby_set_state(moby, 2, -1);
        } else if (use == 4) {
            func_L01_00407EC8(moby);
        }
        if (is_over(use, player->f265A)) {
            stop(vars, player->f2F00);
        }
        break;
    }
    case 2:
        func_L01_00407BC0(moby, player, position);
        func_L01_004068C0(moby, room.frame);
        func_004EE000(vars->player->f2F14);
        func_L01_00407E30(moby, player, &reach, room.frame);
        func_004EE150();
        break;
    }
    timer_tick_short(&vars->f8A);
    timer_tick_short(&vars->f88);
    timer_tick(&vars->f80);
    if (player != NULL && player->f266D != 0 && (vars->f88 != 0 || vars->f8A != 0)) {
        callback_list_append(&draw_callbacks, func_L01_00408EC0, moby);
    }
}
