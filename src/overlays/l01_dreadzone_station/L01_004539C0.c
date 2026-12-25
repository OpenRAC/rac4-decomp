/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad000[0x100];
    f32 f100;
    f32 f104;
    u8 pad108[0x551 - 0x108];
    u8 f551;
} Pad;

typedef struct {
    u8 pad0000[0xA0];
    vu0_q fA0;
    u8 pad00B0[0x1A60 - 0xB0];
    vu0_q f1A60;
    u8 pad1A70[0x26E4 - 0x1A70];
    s32 f26E4;
    u8 pad26E8[0x2F00 - 0x26E8];
    Pad *f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 f2F10;
} Player;

typedef struct Moby Moby;

/* What the script keeps: the numbers of the objects and areas that take part, and its timers. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24[3];
    s32 f30;
    s32 f34;
    f32 f38;
    u8 f3C;
    u8 pad3D[5];
    s16 f42;
    Moby *f44;
    Player *f48;
    Pad *f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
} Vars;

struct Moby {
    vu0_q f0;
    vu0_q f10;
    u8 f20;
    u8 pad21[0x34 - 0x21];
    u16 f34;
    u8 pad36[0x69 - 0x36];
    u8 f69;
    s16 f6A;
    u8 pad6C[0xAC - 0x6C];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 fBE;
    u8 padBF[0xF0 - 0xBF];
    vu0_q fF0;
};

typedef struct {
    u8 pad00[0x30];
    vu0_q f30;
    u8 pad40[0x30];
    vu0_q f70;
} Cuboid;

/* Handlers registered for a class of object. */
typedef struct {
    s32 (*f0)(Moby *);
    s32 (*f4)(Moby *);
    s32 (*f8)(Moby *);
} Hook;

typedef struct {
    u16 count;
    u16 pad2;
    u32 time;
    u32 mask;
} Stat;

extern u8 D_00171D38[];
extern u8 D_00171DE0[];
extern Stat message_records[];
extern u32 D_0021DA70;
extern s32 game_state;
extern s32 current_level;
extern u8 D_0021DE1F;
extern s32 D_0021E824;
extern s32 D_0021E828;
extern u8 draw_callbacks[4];
extern Moby *moby_array;
extern Cuboid *level_cuboids;
extern s32 D_0024AD20[];
extern s16 D_0024AD4C[];
extern Player *hero_pointers[];

extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern s32 timer_tick(s32 *);
extern s32 timer_tick_short(s16 *);
extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 message_request_once(s16, s16, s32);
extern s32 message_request_once_per_level(s16, s16, s32);
extern s32 message_request_after_delay(s16, s16, u32, s32);
extern void moby_delete(Moby *);
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 func_00472518(void *, s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern s32 area_contains_point(vu0_q, s32);
extern void sound_stop_by_index(s32, Moby *);
extern s32 sound_play_class_at(s32, s32, void *, void *, s32);
extern Player *local_hero_get(s32);
extern void hero_teleport(Player *, void *, void *, s32, s32, s32, s32, s32);
extern s32 alpha_mod_install(s32, s32, s32);
extern s32 alpha_mod_uninstall(s32, s32, s32, s32);
extern s32 func_L00_005C98F0(s16, s16, u32, s32);
extern void func_L00_0061E5D0(Moby *, s32, s32);
extern void func_L00_006295A0(s32, s32, s32);
extern s32 func_L01_00454E60(Moby *);
extern void func_L01_00454EE0(Moby *);
extern void func_L01_00455010(Moby *, s32, s32, s32);
extern void func_L01_00455138(Moby *);
extern void func_L01_00455570(Moby *);
extern void func_L01_00455590(Moby *);
extern s32 func_L01_00455718(Moby *, s32);
extern void func_L01_00455CF0(Moby *);
extern void func_L01_00456D48(Moby *);
extern void func_L01_00456D80(Moby *);
extern s32 func_L01_00456DE0(Moby *);
extern s32 func_L01_00456E48(Player *, Moby *, s32);
extern void func_L01_00456F00(Moby *, s32);
extern void func_L01_0056FC88(s16, s32);
extern s32 func_L01_005D8120(u32);
extern s32 func_L01_00626740(s32, Moby *);

/* Sets a flag; says whether it was clear before. */
static __inline__ s32 claim(u8 *flags, s32 mask) {
    if (!(*flags & mask)) {
        *flags |= mask;
        return 1;
    }
    return 0;
}

/* Sets the first flag; says whether it was clear before. */
static __inline__ s32 claim_first(u8 *flags) {
    if ((*flags ^ 1) & 1) {
        *flags |= 1;
        return 1;
    }
    return 0;
}

/* The object with a number; -1 stands for none. */
static __inline__ Moby *moby_at(s32 index) {
    return index != -1 ? moby_array + index : NULL;
}

/* Keeps the player that uses the turret. */
static __inline__ void set_player(Player **slot, Player *player) {
    *slot = player;
}

/* Keeps the target that is to be shot. */
static __inline__ void set_target(Moby **slot, Moby *moby) {
    *slot = moby;
}

/* Forgets how often and when a line has been said. */
static __inline__ void stat_clear(s32 id) {
    message_records[id].count = 0;
    message_records[id].time = 0;
}

/* Counts one more use of a line, with its time and level. */
static __inline__ void stat_add(s32 id) {
    Stat *stat = &message_records[id];
    u32 now;

    if (stat->count <= 0xFFFE) {
        stat->count++;
    }
    now = D_0021DA70;
    if (stat->time < now) {
        stat->time = now;
    }
    stat->mask = stat->mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

/* Reminds the player with a line when its time is a minute past; the first time it only notes the time. */
static __inline__ void remind(s16 line, s32 id) {
    if (func_L01_005D8120(0) & 8) {
        stat_add(id);
    }
    if (message_records[id].time == 0) {
        u32 now = D_0021DA70;

        if (message_records[id].time < now) {
            message_records[id].time = now;
        }
    } else if (D_0021DA70 - message_records[id].time > 3600) {
        message_request_once(line, id, 2);
    }
}

/* The length of a vector on the ground. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* No line is being said and none waits. */
#define QUIET() (D_0024AD20[0] != 1 && D_0024AD4C[0] <= 0)

/* The object that leads the script has not come as far as this one. */
#define BEHIND() (vars->f4 != -1 && D_00222D14[vars->f4].f20 < moby->f20)

/* Runs the script of the turret lesson step by step: puts the player in place, says the lines, shows the targets in turn
 * and waits until each has been aimed at or shot, and reminds players who idle or look away. */
void func_L01_004539C0(Moby *moby) {
    Vars *vars = moby->vars;

    if (func_L01_00454E60(moby)) {
        return;
    }
    if (vars->f4C != NULL) {
        vars->f48->f2F00->f551 = vars->f4C->f551;
    }
    switch (moby->f69) {
    case 0:
        if (vars->f0 != 0 && (D_0021E824 != 0 || D_0021E828 != 1)) {
            moby_delete(moby);
            return;
        }
        if (!claim(&moby->fBE, 2)) {
            Player *player;
            s32 i;

            if (vars->f8 != -1) {
                Hook *hook = class_vtable_get(0xF6E, 0x14, 8);

                if (hook != NULL && hook->f4 != NULL && !hook->f4(moby_array + vars->f8)) {
                    break;
                }
            }
            for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                if (player != NULL && i == vars->f0) {
                    if ((((D_0021DE1F >> i) ^ 1) & 1) || vars->f10 == -1) {
                        vars->f3C = i;
                        set_player(&vars->f48, player);
                        hero_teleport(player, &(level_cuboids + vars->fC)->f30, &(level_cuboids + vars->fC)->f70, -1, 1, 1, 0, 1);
                        func_L01_00454EE0(moby);
                        func_L00_006295A0(0, 0x18, 0);
                        func_L00_006295A0(1, 0x18, 0);
                        if (!D_00171D38[0xA8] || !D_00171D38[0xA9]) {
                            moby_set_state(moby, 13, 4);
                        } else {
                            moby_set_state(moby, 2, 1);
                        }
                    } else {
                        func_L00_006295A0(0, 8, 0);
                        func_L00_006295A0(1, 8, 0);
                        hero_teleport(player, &(moby_array + vars->f10)->f10, &(moby_array + vars->f10)->fF0, -1, 1, 1, 0, 1);
                        vars->f48 = player;
                        moby_set_state(moby, 0x14, 6);
                    }
                    break;
                }
            }
        }
        break;
    case 5:
    case 6: {
        s32 steep = 0;
        s32 idle;

        {
            Player *player;
            s32 i;

            for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                if (player != NULL
                    && angle_distance(0.0f, math_atan2(flat_length(player->f1A60), vu0_load_f(&((f32 *)&player->f1A60)[2]))) > 1.2217305f) {
                    steep = 1;
                }
            }
        }
        if (steep) {
            vars->f5C++;
        } else {
            vars->f5C = 0;
        }
        if (vars->f5C > 480) {
            message_request_once_per_level(0x3092, 0x6CC, 2);
            vars->f5C = 0;
        }
        idle = 0;
        {
            Player *player;
            s32 i;

            for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                if (player != NULL && D_00171DE0[player->f2F10]
                    && (fabs_asm(player->f2F00->f100) < 0.1f || fabs_asm(player->f2F00->f104) < 0.1f)) {
                    idle = 1;
                }
            }
        }
        if (idle && game_state != 2) {
            vars->f60++;
        } else {
            vars->f60 = 0;
        }
        if (vars->f60 > 2400) {
            message_request_once_per_level(0x296C, 0x2E3, 2);
            vars->f60 = 0;
        }
        break;
    }
    case 1:
    case 2:
    case 3:
    case 4:
        break;
    }

    if (moby->f20 < 14) {
        callback_list_append(draw_callbacks, func_L01_00455CF0, moby);
        vars->f64 = 120;
        if (vars->f48 != NULL && !func_L01_00626740(0, moby)) {
            sound_play_class_at(0, 4, moby, &vars->f48->fA0, 0x2120);
        }
    }
    if (moby->f20 >= 14) {
        if (vars->f48 != NULL && func_L01_00626740(0, moby)) {
            sound_stop_by_index(0, moby);
        }
        if (vars->f64 != 0) {
            callback_list_append(draw_callbacks, func_L01_00455CF0, moby);
            timer_tick(&vars->f64);
        }
    }

    switch (moby->f20) {
    case 2:
        if (claim_first(&moby->fBE)) {
            func_L01_00456D80(moby_array + vars->f14);
            vars->f42 = 40;
        }
        if (!message_request_once(0x28EF, 0x267, 2) && timer_tick_short(&vars->f42) && QUIET()) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (BEHIND()) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            vars->f44 = moby_at(vars->f14);
            func_L01_00456F00(vars->f44, 1);
            func_L01_00455010(moby, 1, 1, 0);
        }
        message_request_after_delay(0x28EF, 0x267, 600, 2);
        if (func_L01_00456E48(vars->f48, vars->f44, 0)) {
            func_L01_00455570(moby);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        func_L01_0056FC88(0x28EF, 1);
        if (!func_L01_00455718(moby, 0) || BEHIND()) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            func_L01_00456D48(vars->f44);
            func_L01_00456F00(vars->f44, 0);
            set_target(&vars->f44, NULL);
            func_L01_00456D80(moby_array + vars->f18);
        }
        if (QUIET()) {
            moby_set_state(moby, 5, 2);
        }
        break;
    case 5:
        if (BEHIND()) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            alpha_mod_uninstall(local_hero_get(0)->f26E4, 2, 3, 1);
            vars->f42 = 40;
        }
        if (!message_request_once_per_level(0x28F5, 0x26D, 2) && timer_tick_short(&vars->f42) && QUIET()) {
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6:
        if (BEHIND()) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            vars->f44 = moby_at(vars->f18);
            func_L01_00456F00(vars->f44, 1);
            func_L01_00455010(moby, 1, 1, 1);
        }
        if (vars->f38 == 0.0f) {
            message_request_after_delay(0x28F5, 0x26D, 600, 2);
        }
        if (func_L01_00456E48(vars->f48, vars->f44, 0)) {
            func_L01_00455570(moby);
            moby_set_state(moby, 7, -1);
        }
        break;
    case 7:
        func_L01_0056FC88(0x28F5, 1);
        if (!func_L01_00455718(moby, 0)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            func_L01_00455010(moby, 1, 0x200, 1);
        }
        message_request_after_delay(0x31B4, 0x6F9, 600, 2);
        if (func_L01_00456DE0(vars->f44)) {
            func_L01_00455570(moby);
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8:
        func_L01_0056FC88(0x31B4, 1);
        if (BEHIND()) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            func_L01_00456F00(vars->f44, 0);
            set_target(&vars->f44, NULL);
            func_L01_00456D80(moby_array + vars->f1C);
            moby_array[vars->f1C].f34 &= ~0x4000;
            vars->f42 = 40;
        }
        if (!message_request_once_per_level(0x28F7, 0x26F, 2) && timer_tick_short(&vars->f42) && QUIET()) {
            moby_set_state(moby, 9, -1);
        }
        break;
    case 9:
        if (BEHIND()) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            vars->f44 = moby_at(vars->f1C);
            func_L01_00456F00(vars->f44, 1);
            stat_clear(0x269);
            stat_clear(0x62A);
            func_L01_00455010(moby, 2, 2, 2);
        }
        if (vars->f38 == 0.0f) {
            message_request_after_delay(0x28F7, 0x26F, 600, 2);
        }
        if (func_L01_00456E48(vars->f48, vars->f44, 0)) {
            func_L01_00455570(moby);
            moby_set_state(moby, 10, -1);
        }
        break;
    case 10:
        func_L01_0056FC88(0x28F7, 1);
        if (!func_L01_00455718(moby, 1)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            func_L01_00455010(moby, 1, 0x200, 1);
            moby_array[vars->f1C].f34 |= 0x4000;
        }
        func_L00_005C98F0(0x31B4, 0x6F9, 600, 2);
        if (func_L01_00456DE0(vars->f44)) {
            func_L01_00455570(moby);
            moby_set_state(moby, 11, -1);
        }
        break;
    case 11:
        if (BEHIND()) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            func_L01_00456F00(vars->f44, 0);
            set_target(&vars->f44, NULL);
            alpha_mod_install(local_hero_get(0)->f26E4, 2, 3);
        }
        moby_set_state(moby, 12, 3);
        break;
    case 12:
        if (!BEHIND() && QUIET()) {
            moby_set_state(moby, 13, 4);
        }
        break;
    case 13:
        if (!message_request_once_per_level(0x2FC9, 0x69D, 2) && QUIET()) {
            moby_set_state(moby, 14, -1);
        }
        break;
    case 14:
        if (claim_first(&moby->fBE)) {
            func_L01_00455590(moby);
        }
        message_request_after_delay(0x2F85, 0x65C, 900, 2);
        if (func_00472518(&local_hero_get(vars->f0)->fA0, vars->fC, 0)) {
            message_request_after_delay(0x3096, 0x6D0, 600, 2);
        } else if (!area_contains_point(local_hero_get(vars->f0)->fA0, vars->f20)) {
            moby->f6A = 0;
        }
        if (func_00472518(&local_hero_get(vars->f0)->fA0, vars->f58, 0)) {
            moby_set_state(moby, 15, -1);
        }
        break;
    case 15:
        func_L01_0056FC88(0x3096, 1);
        func_L01_0056FC88(0x2F85, 1);
        moby_set_state(moby, 16, 5);
        break;
    case 16:
        if (claim_first(&moby->fBE)) {
            func_L00_006295A0(0, 0x10, 1);
            func_L00_006295A0(1, 0x10, 1);
        }
        if (!message_request_once_per_level(0x28F9, 0x271, 2)
            && (QUIET() || (D_0021E824 == 0 && D_0021E828 == 1 && moby_array[vars->f4].f20 > moby->f20))) {
            moby_set_state(moby, 17, -1);
        }
        break;
    case 17:
        remind(0x2F92, 0x668);
        if (claim_first(&moby->fBE)) {
            s32 i;

            for (i = 0; i < 3; i++) {
                func_L01_00456D80(moby_array + vars->f24[i]);
                func_L01_00456F00(moby_array + vars->f24[i], 1);
            }
        }
        {
            s32 i;

            for (i = 0; i < 3; i++) {
                if (func_L01_00456DE0(moby_array + vars->f24[i])) {
                    moby_set_state(moby, 18, -1);
                    break;
                }
            }
        }
        func_L00_005C98F0(0x28FB, 0x273, 2100, 2);
        if (D_0021E824 == 0 && D_0021E828 == 1) {
            message_request_once(0x34EE, 0x7F9, 2);
        }
        break;
    case 18: {
        s32 i;
        s32 all;

        remind(0x2F92, 0x668);
        all = 1;
        for (i = 0; i < 3; i++) {
            if (!func_L01_00456DE0(moby_array + vars->f24[i])) {
                all = 0;
            }
        }
        if (all) {
            moby_set_state(moby, 19, -1);
        } else {
            message_request_after_delay(0x28FB, 0x273, 2700, 2);
        }
        break;
    }
    case 19:
        message_request_once_per_level(0x28FC, 0x274, 2);
        moby_set_state(moby, 20, 6);
        break;
    case 20:
        remind(0x2F92, 0x668);
        func_L01_0056FC88(0x28FB, 1);
        if (func_00472518(&local_hero_get(vars->f0)->fA0, vars->f54, 0)) {
            func_L00_0061E5D0(moby_array + vars->f50, 0x11, -1);
            message_request_after_delay(0x28FC, 0x274, 1800, 2);
            message_request_after_delay(0x3098, 0x6D2, 1800, 2);
        } else {
            func_L01_0056FC88(0x3098, 1);
            func_L01_0056FC88(0x28FC, 1);
            func_L01_0056FC88(0x28FB, 1);
        }
        if (vars->f30 != -1) {
            Hook *hook = class_vtable_get(moby_array[vars->f30].fBC, 0x14, 8);

            if (hook == NULL || hook->f4 == NULL || !hook->f4(moby_array + vars->f30)) {
                break;
            }
        }
        D_0021DE1F |= 1 << vars->f0;
        break;
    }
    func_L01_00455138(moby);
}
