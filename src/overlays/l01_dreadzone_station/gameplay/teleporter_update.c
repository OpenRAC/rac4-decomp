/* cflags: @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Player Player;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Player *, s32, s32, s32, s32);
} PlayerVt;

typedef struct {
    u8 pad0[0x1A4];
    s32 f1A4;
} Pad;

typedef struct Moby Moby;

struct Player {
    u8 pad0[0x14];
    PlayerVt *vt;
    u8 pad18[0xA0 - 0x18];
    vu0_q fA0;
    u8 padB0[0x2EC - 0xB0];
    Moby *f2EC;
    u8 pad2F0[0x2FE - 0x2F0];
    s16 f2FE;
    u8 pad300[0x3BA - 0x300];
    s16 f3BA;
    u8 pad3BC[0x25CC - 0x3BC];
    s32 f25CC;
    u8 pad25D0[0x2662 - 0x25D0];
    u8 hidden;
    u8 pad2663[0x2EF0 - 0x2663];
    void *f2EF0;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    Pad *f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 f2F10;
};

typedef struct {
    s32 destination;
    s32 f4;
    u8 pad8[0xC];
    f32 f14;
    f32 f18;
    f32 f1C;
    u8 pad20[4];
    f32 f24;
    s32 f28;
    s32 f2C;
    f32 f30;
    s32 f34;
    u8 pad38[4];
    s32 blink_timer;
    u8 pad40[4];
    f32 flash;
    f32 f48;
    f32 f4C;
    s32 timer;
    s32 f54;
    u8 pad58[8];
    f32 f60;
    u8 pad64[4];
    f32 f68;
    Player *traveler;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 f20;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[0x60 - 0x31];
    s32 f60;
    u8 pad64[0xAC - 0x64];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
    u8 padBF[0xF0 - 0xBF];
    vu0_q rot;
};

typedef struct {
    vu0_q rows[3];
} Damage;

typedef struct {
    s32 f0;
    u8 pad4[0x18];
} Slot;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
} View;

extern s32 game_state;
extern s32 current_level;
extern s32 D_0021EBDC;
extern u8 draw_callbacks[4];
extern s32 D_00222B50[2];
extern Moby *moby_array;
extern View cameras;
extern Player *hero_pointers[];
extern Slot D_003B6F78[];
extern f32 D_00222A60;

extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern void func_004494E8(s32, s32);
extern s32 timer_tick(s32 *);
extern f32 math_sin(f32);
extern s32 color_mix(s32, s32, f32);
extern f32 rand_angle(void);
extern void moby_set_state(Moby *, s32, s32);
extern void func_004742B0(Damage *, Moby *, s32, vu0_q, f32);
extern f32 math_approach(f32 *, f32, f32);
extern s32 func_0047B7F8(s32, s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void hero_teleport(Player *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern s32 func_00525120(Player *);
extern s32 coll_test_sphere(vu0_q *, s32, void *, Damage *, f32);
extern void chunk_switch(s32, s32);
extern void func_L01_0045E510(Moby *);
extern void func_L01_0045E590(Player *, f32);
extern void func_L01_0045E690(Player *);
extern void func_L01_0045E718(Moby *);
extern void func_L01_0045E880(Moby *);
extern void teleporter_speck_spawn(Moby *, f32);
extern void func_L01_00591C18(Moby *, s32, s32);
extern void water_start_ripple_patch(s32, s32);
extern void func_L01_0068B198(Player *, vu0_q *, s32, f32);

/* Whether the teleporter leads to a place in the same part of the level. */
static __inline__ s32 stays_here(Vars *vars) {
    return vars->f2C < 0;
}

/* Marks the state as entered; whether it was not yet. */
static __inline__ s32 entered(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ void set_point(vu0_q *v, vu0_q to) {
    *v = to;
}

/* Raises a point. */
static __inline__ void add_to_z(vu0_q *v, vu0_q z) {
    *v = vu0_add_z(*v, z);
}

/* The distance between two points on the ground plane. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    a = vu0_sub_xyz(a, b);
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(a, a)), saved));
}

/* Updates a teleporter: waits for a player to step on it and press the button, fades the player out, moves the player to
 * the teleporter it leads to (after loading another part of the level when one is set) and fades the player in again. */
void teleporter_update(Moby *moby) {
    Vars *vars = moby->vars;

    if (game_state == 2 && moby->f20 != 8) {
        func_L01_00591C18(moby, 1, -1);
    }
    switch (moby->f20) {
    case 0:
        moby->f30 = 255;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vars->flash >= 0.0f) {
            vars->flash -= 0.05f;
            D_00222A60 = vars->flash;
        }
        if (vars->destination != -1) {
            s32 i;
            Player *player;

            for (i = 0, player = hero_pointers[0]; i < 10; i++, player = hero_pointers[i]) {
                if (player != 0 && player->f2EC == moby && player->f2FE == 0 && player->f25CC != 20 &&
                    distance_xy(moby->pos, player->fA0) < 1.5f && player->f25CC != 125) {
                    func_0047B7F8(i, 12, 0x255B);
                    if ((player->f2F00->f1A4 & 0x10) && D_003B6F78[i].f0 == 12 && game_state != 2) {
                        Damage damage;

                        sound_play_moby(0, 0, moby);
                        vars->f48 = rand_angle();
                        vars->f4C = 0.029088823f;
                        vars->f14 = 0.3f;
                        vars->f60 = 0.8f;
                        vars->f18 = 0.8f;
                        vars->f1C = 1.0f;
                        vars->f68 = 1.0f;
                        func_L01_0068B198(player, &moby->pos, 0, *((f32 *)&moby->rot + 2));
                        func_004742B0(&damage, moby, 0x800, *(vu0_q *)D_00222B50, 20.0f);
                        coll_test_sphere(&moby->pos, 0x800, player->f2EF0, &damage, 1.5f);
                        vars->traveler = player;
                        vars->f54 = 6;
                        moby_set_state(moby, 2, -1);
                    }
                }
            }
        }
        break;
    case 2: {
        s32 status = func_00525120(vars->traveler);

        vars->traveler->f3BA = 5;
        water_start_ripple_patch(vars->traveler->f2F10, 5);
        if (status == 2 || timer_tick(&vars->f54)) {
            vars->f24 = 1.95f;
            vars->timer = 60;
            moby_set_state(moby, 4, -1);
        } else if (status == 0) {
            moby_set_state(moby, 5, -1);
        }
        break;
    }
    case 4:
        vars->traveler->f3BA = 5;
        water_start_ripple_patch(vars->traveler->f2F10, 5);
        if (vars->timer != 0) {
            timer_tick(&vars->timer);
            if (vars->timer % 10 == 0) {
                {
                    s32 i;

                    for (i = 0; i < 200; i++) {
                        func_L01_0045E718(moby);
                    }
                }
            }
            {
                s32 i;

                for (i = 0; i < (90 - vars->timer) / 8; i++) {
                    teleporter_speck_spawn(moby, 1.0f);
                }
            }
            teleporter_speck_spawn(moby, 1.0f);
            func_L01_0045E590(vars->traveler, vars->timer / 60.0f);
            if (vars->timer == 0) {
                vars->flash = 0.6f;
                if (vars->f28 < 0 && vars->f2C < 0) {
                    D_00222A60 = 0.6f;
                }
                cameras.f20 = 0.1f;
                cameras.f28 = 40;
                cameras.f2C = 0;
                vars->traveler->hidden = 1;
                vars->traveler->vt->f3C(vars->traveler, 0, 1, 0, 1);
                vars->timer = 80;
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        vars->traveler->f3BA = 5;
        water_start_ripple_patch(vars->traveler->f2F10, 5);
        if (vars->flash >= 0.0f) {
            vars->flash -= 0.05f;
            D_00222A60 = vars->flash;
        }
        if (vars->timer != 0) {
            {
                s32 i;

                for (i = 0; i < (vars->timer - 8) / 8; i++) { teleporter_speck_spawn(moby, vars->timer / 80.0f); }
            }
            vars->traveler->vt->f3C(vars->traveler, 0, 1, 0, 1);
            vars->traveler->hidden = 1;
            timer_tick(&vars->timer);
        } else {
            vars->traveler->hidden = 1;
            if (vars->f28 >= 0 || vars->f2C >= 0) {
                moby_set_state(moby, 6, -1);
                if (current_level == 1 || current_level == 21) {
                    /* FAKEMATCH: the disc tests the level here and does nothing with it. Only an insn in the arm keeps
                     * jump2 from sending the first branch past the arm's jump once cross-jumping has emptied the block. */
                    __asm__("");
                }
            } else {
                vu0_q pos;
                Moby *target = &moby_array[vars->destination];
                Vars *there;

                if (vars->f4 != -1) {
                    target = &moby_array[vars->f4];
                }
                there = target->vars;
                set_point(&pos, target->pos);
                func_004494E8(16, 0);
                pos = vu0_add_z(pos, vu0_const_x(0x3E4CCCCD));
                hero_teleport(vars->traveler, &pos, &target->rot, 0, 1, 1, 0, 1);
                vars->f24 = 1.95f;
                sound_play_moby(1, 0, target);
                there->f24 = 0.0f;
                there->f48 = vars->f48;
                there->f4C = vars->f4C;
                there->f60 = vars->f60;
                there->f14 = vars->f14;
                there->f18 = vars->f18;
                there->f1C = vars->f1C;
                there->traveler = vars->traveler;
                target->f20 = 5;
                target->vars->timer = 60;
                func_L01_0045E690(vars->traveler);
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    case 5:
        if (vars->f24 < 1.95f) {
            if (vars->timer != 0) {
                vars->traveler->vt->f3C(vars->traveler, 0, 1, 0, 1);
                vars->traveler->hidden = 1;
                timer_tick(&vars->timer);
                if (vars->timer % 10 == 0) {
                    {
                        s32 i;

                        for (i = 0; i < 200; i++) {
                            func_L01_0045E880(moby);
                        }
                    }
                }
                {
                    s32 i;

                    for (i = 0; i < (90 - vars->timer) / 8; i++) {
                        teleporter_speck_spawn(moby, 1.0f);
                    }
                }
                if (vars->timer == 0) {
                    func_L01_0045E690(vars->traveler);
                    vars->flash = 0.6f;
                    if (vars->f28 < 0 && vars->f2C < 0) {
                        D_00222A60 = 0.6f;
                    }
                    cameras.f20 = 0.1f;
                    cameras.f28 = 40;
                    cameras.f2C = 0;
                    vars->traveler->hidden = 0;
                    vars->traveler->vt->f3C(vars->traveler, 0, 1, 0, 1);
                    moby_set_state(moby, 1, -1);
                }
            }
            math_approach(&vars->f24, 1.95f, 0.016666668f);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 7:
        vars->traveler->f3BA = 5;
        water_start_ripple_patch(vars->traveler->f2F10, 5);
        if (entered(moby)) {
            vars->f30 = 0.0f;
        }
        vars->f30 += 0.02f;
        vars->traveler->hidden = 1;
        if (vars->f30 >= 1.2f) {
            vars->traveler->vt->f3C(vars->traveler, 0, 1, 0, 1);
            vars->timer = 80;
            moby_set_state(moby, 5, -1);
            vars->f24 = 0.0f;
            sound_play_moby(1, 0, moby);
        }
        callback_list_append(draw_callbacks, func_L01_0045E510, moby);
        break;
    case 6:
        vars->traveler->f3BA = 5;
        water_start_ripple_patch(vars->traveler->f2F10, 5);
        if (entered(moby)) {
            vars->f30 = 1.0f;
            if (vars->f2C >= 0) {
                D_0021EBDC = 1;
                moby_set_state(moby, 8, -1);
                break;
            }
        }
        if (stays_here(vars)) {
            vars->f30 -= 0.02f;
            vars->traveler->hidden = 1;
            if (vars->f30 <= -0.2f) {
                vu0_q pos;
                Moby *target = &moby_array[vars->destination];

                target->vars->traveler = vars->traveler;
                target->f20 = 7;
                moby_set_state(moby, 1, -1);
                vars->f24 = 1.95f;
                if (vars->f34 >= 0) {
                    if (vars->f28 >= 0) {
                        chunk_switch(vars->f28, vars->f34);
                    }
                } else if (vars->f28 >= 0) {
                    chunk_switch(vars->f28, 0);
                }
                pos = target->pos;
                add_to_z(&pos, vu0_const_x(0x3E4CCCCD));
                hero_teleport(vars->traveler, &pos, &target->rot, -1, 1, 1, 0, 1);
                moby_set_state(moby, 1, -1);
            }
            callback_list_append(draw_callbacks, func_L01_0045E510, moby);
        }
        break;
    }
    if (timer_tick(&vars->blink_timer)) {
        vars->blink_timer = 60;
    }
    moby->f60 = color_mix(0x80B0B0B0, 0x80505050, math_sin(vars->blink_timer * 6.2831855f / 60.0f) * 0.5f + 0.5f);
}
