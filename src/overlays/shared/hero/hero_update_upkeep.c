/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x3C];
    s32 (*f3C)(Hero *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*f4C)(Hero *);
} HeroVt;

typedef struct {
    u8 pad0[0x1C];
    s32 (*f1C)(void *, s32);
} ObjVt;

typedef struct {
    u8 pad0[0x14];
    ObjVt *f14;
} Obj510;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} MobyClass;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x23 - 0x20];
    u8 f23;
    MobyClass *f24;
    u8 pad28[0x70 - 0x28];
    f32 scale;
    u16 f74;
    u8 pad76[0xB8 - 0x76];
    Moby *fB8;
    s16 class_id;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];
};

typedef struct {
    u8 pad0[0x1A0];
    s32 f1A0;
    u8 pad1A4[0x1D4 - 0x1A4];
    s32 f1D4;
} Sub2F00;

typedef struct {
    s32 w;
    u8 pad4[0xC];
} Timer16;

struct Hero {
    u8 pad0[0x14];
    HeroVt * f14;
    u8 pad18[0x8];
    vu0_q f20[4];
    u8 pad60[0x40];
    vu0_q fA0;
    u8 padB0[0x30];
    vu0_q fE0;
    vu0_q fF0;
    u8 pad100[0x10];
    vu0_q f110;
    u8 pad120[0x10];
    vu0_q f130;
    u8 pad140[0x10];
    vu0_q motion;
    u8 pad160[0x50];
    f32 f1B0;
    u8 pad1B4[0x10];
    f32 f1C4;
    u8 pad1C8[0x18];
    vu0_q f1E0;
    u8 pad1F0[0x1C];
    Moby * f20C;
    u8 pad210[0x70];
    vu0_q f280;
    u8 pad290[0x3C];
    f32 f2CC;
    u8 pad2D0[0x1C];
    Moby * f2EC;
    s32 f2F0;
    u8 pad2F4[0xA];
    s16 f2FE;
    u8 pad300[0x70];
    s32 f370;
    s32 f374;
    s32 f378;
    s32 f37C;
    s32 f380;
    s32 f384;
    s16 f388;
    s16 f38A;
    s32 f38C;
    s32 f390;
    s32 f394;
    s32 f398;
    s16 f39C;
    s16 f39E;
    s16 f3A0;
    s16 f3A2;
    u8 pad3A4[0x2];
    s16 f3A6;
    s16 f3A8;
    s16 f3AA;
    s16 f3AC;
    s16 f3AE;
    s16 f3B0;
    u8 pad3B2[0x2];
    s32 f3B4;
    s16 f3B8;
    s16 f3BA;
    s16 f3BC;
    s16 f3BE;
    s16 f3C0;
    s16 f3C2;
    s16 f3C4;
    s16 f3C6;
    s16 f3C8;
    s16 f3CA;
    s16 f3CC;
    s16 f3CE;
    s16 f3D0;
    s16 f3D2;
    s16 f3D4;
    s16 f3D6;
    s16 f3D8;
    s16 f3DA;
    u8 pad3DC[0x4];
    s16 f3E0;
    s16 f3E2;
    u8 pad3E4[0x4];
    s32 f3E8;
    f32 weapon_cooldown;
    s32 f3F0;
    s32 f3F4;
    u8 pad3F8[0x6];
    s16 f3FE;
    u8 pad400[0x2];
    s16 f402;
    s16 f404;
    s16 f406;
    s16 f408;
    s16 f40A;
    u8 pad40C[0x4];
    s16 f410;
    s16 f412;
    u8 pad414[0x4];
    s16 f418;
    u8 pad41A[0x2];
    s16 f41C;
    s16 explode_timer;
    s16 f420;
    s16 f422;
    u8 pad424[0x1D0];
    s16 strafe_held;
    u8 pad5F6[0x14EA];
    s32 f1AE0;
    u8 pad1AE4[0xAE0];
    f32 time_step;
    u8 pad25C8[0x4];
    s32 state;
    u8 pad25D0[0x4];
    s32 state_type;
    u8 pad25D8[0x81];
    u8 f2659;
    u8 anim_layer_active;
    u8 pad265B[0x8];
    u8 f2663;
    u8 pad2664[0x9];
    u8 is_local;
    u8 pad266E[0x4];
    u8 f2672;
    u8 pad2673[0x7D];
    vu0_q f26F0[32];
    u8 pad28F0[0x388];
    s32 f2C78;
    s32 f2C7C;
    u8 pad2C80[0x104];
    Timer16 f2D84[4];
    u8 pad2DC4[0x5C];
    f32 f2E20;
    f32 f2E24;
    f32 f2E28;
    u8 pad2E2C[0x28];
    s16 f2E54;
    u8 pad2E56[0x80];
    u8 f2ED6;
    u8 pad2ED7[0x9];
    s32 f2EE0;
    u8 pad2EE4[0xC];
    Moby * moby;
    u8 pad2EF4[0xC];
    Sub2F00 * pad;
    u8 pad2F04[0xC];
    s32 player_index;
    s32 f2F14;
    u8 pad2F18[0x34];
    Moby * f2F4C;
    u8 pad2F50[0x60];
    f32 f2FB0;
    s32 f2FB4;
    u8 f2FB8;
    u8 pad2FB9[0x7];
    f32 f2FC0;
    u8 f2FC4;
    u8 pad2FC5[0x4];
    u8 f2FC9;
    u8 f2FCA;
};

typedef struct {
    u8 pad0[0x12];
    s16 f12;
    u8 pad14[0x1E - 0x14];
    u8 f1E;
} PlayerXp;

typedef struct {
    u8 pad0[0x32];
    s8 f32;
    u8 pad33[1];
    s8 f34;
    s8 f35;
} Cfg;

typedef struct {
    u8 pad0[0x2F00];
    s32 f2F00;
} Player343;

typedef struct {
    u8 pad0[0x2B0];
    Moby *f2B0;
    u8 pad2B4[4];
    Hero *f2B8;
    u8 pad2BC[0x2F0 - 0x2BC];
    f32 f2F0;
} Vehicle;

typedef struct {
    s32 (*f0)(Moby *, Moby *, Hero *);
    u8 pad4[0x14 - 4];
    f32 f14;
    f32 f18;
    u8 pad1C[0x88 - 0x1C];
    Vehicle *(*f88)(Moby *);
} Hook;

extern s32 is_multiplayer;
extern s32 D_0021E6B8;
extern s32 game_state;
typedef struct { s32 v; } Word;
extern Word game_frame_count;
typedef struct { f32 rate; } Rate;
extern Rate seconds_per_frame;
extern Cfg *match_rules;
typedef struct { u8 pad0[4]; u8 f4; u8 pad5[3]; } Flags;
extern Flags D_0021DE38;
extern s32 D_001DFC60[];
extern PlayerXp D_00171B40;
typedef struct { u8 pad0[0xA8]; u8 fA8[8]; } Options;
extern Options D_00171D38;
extern Player343 *hero_by_player[];
extern s32 D_00222260;
extern s32 D_00222290;
typedef struct { u16 v; } Bits;
Bits D_00220530 = {0x1002};
Moby *D_002204D0 = 0;
s32 D_002204D4 = -1;

extern void func_L00_006C6600(Hero *);
extern void func_0047EB60(Moby *, s32);
extern void func_L00_0061E7D8(s32, s32);
extern void func_00461E08(s32);
extern s32 func_0048F878(s32, s32, void *, s32);
extern void func_L00_006D1E38(Hero *);
extern s32 func_0048F808(s32);
extern void func_L00_0061E448(s32, s32);
extern void func_L00_0061E468(s32, s32);
extern s32 timer_tick_short(s16 *);
extern s32 timer_tick(s32 *);
extern s32 func_004535A0(f32 *);
extern s32 func_004908D0(s32, s32);
extern void sound_play_class_on_moby(s32, s32, Moby *, s32);
extern void func_L00_006BBF80(Hero *);
extern void func_0044EC80(void *, Moby *, vu0_q, s32, f32, s32, s32);
extern void func_00523780(Hero *);
extern void func_005239C8(Hero *);
extern void func_L00_006AE118(Hero *);
extern void func_L00_006AE158(Hero *);
extern void func_L00_006AE198(Hero *);
extern void func_004DFF28(s32 *, Moby *, s32);
extern Obj510 *func_00510EE0(Moby *);
extern Hook *class_vtable_get(s32, s32, s32);
extern void moby_damage_queue_hit(Moby *, Moby *, f32, s32, vu0_q, vu0_q);
extern vu0_q moby_inverse_rotate_vector(Moby *, vu0_q, s32);
extern void func_L00_006C8118(Hero *, Moby *, f32);
extern void message_request_once(s32, s32, s32);
extern s32 func_00515718(Hero *);
extern f32 func_00524B88(Hero *, vu0_q *);
extern s32 func_L00_005A00F8(void);
extern void func_00519958(Hero *, s32);
extern void hero_push_off_contact(Hero *);
extern void func_005241C0(Hero *, vu0_q *, vu0_q *, f32);

typedef struct { u8 f; } Flag;

/* Returns d with its x, y and z taken from s. */
static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
}

/* Returns rate times value times step. */
static __inline__ f32 scaled(f32 rate, f32 value, f32 step) {
    return rate * value * step;
}

/* Returns a divided by b. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* Returns a times b. */
static __inline__ f32 times(f32 a, f32 b) {
    return a * b;
}

/* Length of a vector. */
static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones, sum, root;

    ones = vu0_ones();
    sum = vu0_sum_xyz(vu0_square(v), ones);
    root = vu0_sqrt(sum, saved);
    return vu0_read_x(root);
}

/* a - b, with b read first. */
static __inline__ vu0_q sub_from(vu0_q b, vu0_q a) {
    return vu0_sub_xyz(a, b);
}

/* Length of a vector, summed in its square. */
static __inline__ f32 length_sum(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones, sum, root;

    ones = vu0_ones();
    sum = vu0_reduce_xyz(vu0_square(v), ones);
    root = vu0_sqrt(sum, saved);
    return vu0_read_x(root);
}

/* Whether the player on this machine drives the hero in a multiplayer game. */
static __inline__ s32 is_local(Hero *hero) {
    s32 r = 0;
    if (is_multiplayer == 1 && (u8)match_rules->f32 != 0 && hero->f2F14 == 1) {
        r = 1;
    }
    return r;
}

/* Runs the hero's per-frame upkeep: counts down his timers, keeps his view and attachments up to date and watches for being stuck. */
void hero_update_upkeep(Hero *hero) {
    s32 press0;
    s32 press1;
    s32 i;

    if (hero->f2672 == 0) {
        func_L00_006C6600(hero);
    }
    if (is_multiplayer != 1) {
        hero->moby->scale = hero->moby->f24->f24 * 1.2f;
        if (hero->f418 != 0) {
            hero->moby->f74 = 0;
            hero->moby->f74 |= 0xFFE;
        } else {
            hero->moby->f74 = 0;
            hero->moby->f74 |= D_00220530.v;
        }
        if (hero->player_index == 0) {
            hero->f2F14 = 1;
        }
        func_0047EB60(hero->moby, hero->f2F14);
        if (D_00171B40.f1E + 1 >= 2) {
            func_L00_0061E7D8(hero->f14->f4C(hero), D_00171B40.f1E + 1);
        }
        if (D_0021DE38.f4 != 0 && D_001DFC60[0] != 0x10) {
            func_00461E08(0x10);
            hero->f2FCA = 1;
        }
        if (D_0021DE38.f4 == 0 && D_001DFC60[0] == 0x10) {
            func_00461E08(D_00171B40.f12);
            hero->f2FCA = 0;
        }
    }
    if (is_multiplayer == 0 && D_0021E6B8 == 1 && hero->f2FB8 != 0) {
        if (func_0048F878(0x200, 0x1E, &press0, hero_by_player[0]->f2F00) != 0
            && func_0048F878(0x200, 0x1E, &press1, hero_by_player[1]->f2F00) != 0) {
            hero->f40A = 0x708;
            hero->f2FB0 = 4.0f;
            func_L00_006D1E38(hero);
        } else if (func_0048F878(0x400, 0x1E, &press0, hero_by_player[0]->f2F00) != 0
            && func_0048F878(0x400, 0x1E, &press1, hero_by_player[1]->f2F00) != 0) {
            hero->f408 = 0x708;
            hero->f2FB4 = 3;
            func_L00_006D1E38(hero);
        }
    }
    hero->f370 += hero->time_step;
    hero->f374 += hero->time_step;
    hero->f378 += hero->time_step;
    hero->f37C += hero->time_step;
    if (hero->f2EE0 != 0) {
        s32 bit = 1;
        if (D_00171D38.fA8[hero->player_index] != 0) {
        } else {
            bit = 4;
        }
        if (!(func_0048F808((s32)hero->pad) & bit) || hero->state == 2) {
            timer_tick(&hero->f2EE0);
        } else if (hero->is_local != 0) {
            hero->f2EE0 = 5;
            func_L00_0061E448(hero->f14->f4C(hero), 5);
        }
    }
    timer_tick_short(&hero->f3BA);
    timer_tick_short(&hero->f3B8);
    timer_tick_short(&hero->f39C);
    timer_tick_short(&hero->f38A);
    timer_tick_short(&hero->f3B0);
    timer_tick_short(&hero->f3C4);
    timer_tick_short(&hero->f3C6);
    timer_tick(&hero->f398);
    timer_tick_short(&hero->f3A8);
    timer_tick_short(&hero->f388);
    timer_tick_short(&hero->f3C2);
    timer_tick_short(&hero->f3A0);
    if (hero->weapon_cooldown < 0.015f) {
        hero->weapon_cooldown = 0.0f;
    }
    func_004535A0(&hero->weapon_cooldown);
    timer_tick_short(&hero->f3BC);
    timer_tick_short(&hero->f3CA);
    timer_tick_short(&hero->f3D2);
    timer_tick_short(&hero->f3A6);
    timer_tick_short(&hero->f3CC);
    timer_tick_short(&hero->f3D0);
    timer_tick_short(&hero->f3AA);
    timer_tick_short(&hero->f3C8);
    timer_tick_short(&hero->f3A2);
    timer_tick_short(&hero->f3D4);
    timer_tick_short(&hero->f3BE);
    timer_tick_short(&hero->f3D6);
    timer_tick_short(&hero->f3D8);
    timer_tick_short(&hero->f3DA);
    timer_tick_short(&hero->f3AE);
    timer_tick_short(&hero->f39E);
    timer_tick_short(&hero->f3E0);
    timer_tick_short(&hero->f3AC);
    timer_tick_short(&hero->f3E2);
    timer_tick(&hero->f3F4);
    timer_tick(&hero->f3E8);
    timer_tick_short(&hero->f3FE);
    timer_tick_short(&hero->f402);
    timer_tick_short(&hero->f404);
    timer_tick_short(&hero->f406);
    timer_tick_short(&hero->f412);
    timer_tick(&hero->f390);
    timer_tick(&hero->f394);
    timer_tick_short(&hero->f418);
    timer_tick_short(&hero->f2E54);
    timer_tick_short(&hero->f41C);
    if (hero->explode_timer != 0) {
        if (is_multiplayer == 1 && hero->explode_timer == 0x1E) {
            sound_play_class_on_moby(0x3C, 0, hero->moby, 0x251C);
        }
        if (timer_tick_short(&hero->explode_timer) != 0) {
            func_L00_006BBF80(hero);
        }
    }
    timer_tick_short(&hero->f420);
    timer_tick_short(&hero->f422);
    if (is_multiplayer == 1 && hero->anim_layer_active != 0 && hero->f422 != 0) {
        hero->f422 = 0;
    }
    if (hero->f2FC4 != 0 && hero->state_type != 0xF) {
        func_L00_0061E468(hero->f14->f4C(hero), 0);
        hero->f2FC4 = 0;
    }
    if (hero->state == 0x66 || hero->state == 0x64) {
        hero->f404 = 0x19;
    }
    if (is_multiplayer == 0 && D_0021E6B8 == 0 && hero->f390 == 0) {
        hero->f2FC0 = 1.0f;
        if (D_0021DE38.f4 != 0) {
            hero->f2FC0 = 1.2f;
        }
    }
    if (hero->f412 != 0) {
        func_0044EC80(&D_00222260, hero->moby, *(vu0_q *)&D_00222290, 0xFFFF, 1.0f, 0, 0);
    }
    if (timer_tick_short(&hero->f408) != 0) {
        hero->f2FB4 = 0;
    }
    if (timer_tick_short(&hero->f40A) != 0) {
        hero->f2FB0 = 1.0f;
    }
    if (hero->state_type != 0x14 && hero->state != 0x7A) {
        hero->f3F0 += hero->time_step;
    } else {
        hero->f3F0 = 0;
    }
    if (game_state == 2) {
        func_00523780(hero);
        hero->f2FC9 = 1;
        hero->f2663 = 1;
    }
    if (hero->f2FC9 != 0 && game_state != 2) {
        hero->f2FC9 = 0;
        hero->f2663 = 0;
        func_005239C8(hero);
    }
    func_L00_006AE118(hero);
    if (is_multiplayer == 1) {
        Flag hit;

        hit.f = 0;
        if (hero->f20C != 0 && hero->f20C->class_id == 0x1099 && vu0_lane_z(hero->f20C->position) < vu0_lane_z(hero->fA0)) {
            hit.f = hero->state != 7;
        }
        if (hit.f) {
            hero->f14->f3C(hero, 7, 1, 0, 1);
        }
        if (match_rules->f32 != 0) {
            if (hero->f2F14 == 1 && hero->f2ED6 == 0) {
                func_L00_006AE158(hero);
                if (D_002204D0 != 0) {
                    D_002204D0->position = hero->moby->position;
                }
            }
            if (D_002204D0 != 0) {
                func_004DFF28(&D_002204D4, D_002204D0, 1);
            }
        }
        func_L00_006AE198(hero);
        if ((u8)match_rules->f32 != 0 && hero->f2F14 == 1) {
            if (match_rules->f34 != 0) {
                f32 speed;
                s32 floor;
                s32 minimum;
                s32 level;

                speed = ratio(length_xyz(hero->motion), 0.13333334f);
                floor = 0xF;
                minimum = 0;
                if (hero->is_local != 0) {
                    minimum = floor;
                }
                level = speed * speed * 64.0f;
                if (speed > 0.01f && match_rules->f35 == 0) {
                    if (level <= 7) {
                        level = 8;
                    }
                } else {
                    level = minimum;
                }
                if (level >= 0x81) {
                    level = 0x80;
                }
                if (hero->moby->f23 < level) {
                    hero->moby->f23 = level;
                    hero->f410 = (s32)times(level * 0.0078125f, 180.0f);
                } else {
                    timer_tick_short(&hero->f410);
                    level = ratio(hero->f410, 180.0f) * 128.0f;
                    if (speed > 0.01f && match_rules->f35 == 0) {
                        if (level <= 7) {
                            level = 8;
                        }
                    } else {
                        if (level <= minimum) {
                            level = minimum;
                        }
                    }
                    if (level >= 0x81) {
                        level = 0x80;
                    }
                    hero->moby->f23 = level;
                }
            } else {
                hero->moby->f23 = 0x80;
            }
        }
    }
    if (hero->anim_layer_active != 0) {
        hero->f38C += hero->time_step;
    } else {
        hero->f38C = 0;
    }
    if (!(hero->pad->f1A0 & func_004908D0(4, hero->player_index))) {
        hero->f3CE = 0;
    }
    if (hero->pad->f1D4 != 0) {
        hero->f380 = 0;
        hero->f384 += hero->time_step;
    } else {
        hero->f384 = 0;
        hero->f380 += hero->time_step;
    }
    if (hero->f20C != 0 && (hero->f3E8 == 0 || hero->f2F4C != hero->f20C)) {
        if (hero->f20C->class_id == 0x205E) {
            Moby *target;
            Obj510 *obj;
            Hook *hook;

            if (hero->state == 0x37) {
                hero->f14->f3C(hero, 0x16, 1, 0, 1);
            }
            target = hero->f20C->fB8;
            obj = func_00510EE0(target);
            if (is_multiplayer == 1 && (hero->f3E8 == 0 || hero->f2F4C != target)
                && (obj == 0 || obj->f14->f1C(obj, hero->f2F14) == 0)) {
                hook = class_vtable_get(target->class_id, 0, 0x48);
                if (hook != 0 && hook->f0(target, hero->f20C, hero) != 0) {
                    Vehicle *veh;
                    Moby *what;
                    vu0_q dir;

                    dir = vu0_set_z(vu0_sub_xyz(hero->fA0, target->position), vu0_const_x(0));
                    dir = vu0_resize_at(&dir, scaled(seconds_per_frame.rate, 10.0f, hero->time_step));
                    dir = vu0_set_z(dir, vu0_float_x(scaled(seconds_per_frame.rate, 4.0f, hero->time_step)));
                    veh = class_vtable_get(target->class_id, 6, 0xD0)->f88(target);
                    what = veh->f2B0;
                    if (veh->f2B8 != 0) {
                        what = veh->f2B8->moby;
                    }
                    if (is_multiplayer == 1 && (u8)match_rules->f32 != 0 && hero->f2F14 == is_multiplayer) {
                        moby_damage_queue_hit(hero->moby, what, 50.0f, 1, hero->f1E0, dir);
                    } else if (hero->f2F0 >= 0xB && hero->f2EC != hero->f20C && hero->f2EC != target) {
                        hero->f3A0 = 2;
                        moby_damage_queue_hit(hero->moby, what, 1000.0f, 8, hero->f1E0, dir);
                    } else {
                        moby_damage_queue_hit(hero->moby, what, 5.0f, 1, hero->f1E0, dir);
                    }
                }
            }
        } else {
            Hook *hook;
            Obj510 *obj;

            hook = class_vtable_get(hero->f20C->class_id, 6, 0xD0);
            if (hook != 0) {
                if (hero->state == 0x37) {
                    hero->f14->f3C(hero, 0x16, 1, 0, 1);
                }
                obj = func_00510EE0(hero->f20C);
                if (is_multiplayer == 1 && (obj == 0 || obj->f14->f1C(obj, hero->f2F14) == 0)) {
                    if (hook->f14 > 0.0f) {
                        Moby *target = hero->f20C;
                        Vehicle *veh = hook->f88(target);
                        f32 speed = veh != 0 ? fabs_asm(veh->f2F0) : 0.0f;
                        if (hook->f14 < speed) {
                            vu0_q side;
                            vu0_q dir;
                            Moby *what;
                            s32 mine;
                            f32 amount;

                            side = moby_inverse_rotate_vector(target, sub_from(target->position, hero->fA0), 0);
                            if (vec_y(side) < 0.0f) {
                                side = copy_xyz(side, vu0_pack(vu0_pair_const(0, 0xBF800000), vu0_pair_const(0, 0)));
                            } else {
                                side = copy_xyz(side, vu0_pack(vu0_pair_const(0, 0x3F800000), vu0_pair_const(0, 0)));
                            }
                            side = vu0_turn_self(side, target->basis);
                            side = vu0_resize_at(&side, scaled(seconds_per_frame.rate, 10.0f, hero->time_step));
                            dir = side;
                            dir = vu0_set_z(dir, vu0_float_x(scaled(seconds_per_frame.rate, 4.0f, hero->time_step)));
                            what = veh->f2B0;
                            if (veh->f2B8 != 0) {
                                what = veh->f2B8->moby;
                            }
                            mine = is_local(hero);
                            if (mine == 0) {
                                if (hero->f2F0 >= 0xB && hero->f2EC != target) {
                                    hero->f3A0 = 2;
                                    moby_damage_queue_hit(hero->moby, what, 1000.0f, 8, hero->f1E0, dir);
                                } else {
                                    amount = MIN(speed / hook->f18, 1.0f) * 4.0f + 2.0f;
                                    moby_damage_queue_hit(hero->moby, what, amount, 1, hero->f1E0, dir);
                                    if (amount < hero->f2E20) {
                                        func_L00_006C8118(hero, hero->f20C, 1.01f);
                                    }
                                }
                            } else {
                                amount = MIN(speed / hook->f18, 1.0f) * 25.0f + 10.0f;
                                moby_damage_queue_hit(hero->moby, what, amount, 1, hero->f1E0, dir);
                                func_L00_006C8118(hero, hero->f20C, 1.25f);
                            }
                        }
                    }
                } else if (obj != 0 && obj->f14->f1C(obj, hero->f2F14) != 0) {
                    func_L00_006C8118(hero, hero->f20C, 1.01f);
                }
            }
        }
    }
    if (is_multiplayer == 1 && hero->is_local != 0 && hero->f2659 == is_multiplayer) {
        message_request_once(0x2994, 0x30B, 2);
    }
    if (hero->f2659 != 0 && hero->state_type == 0 && hero->f2F0 != 0) {
        f32 limit = scaled(seconds_per_frame.rate, 0.1f, hero->time_step);
        if (hero->f1B0 < limit && hero->f1C4 < limit) {
            hero->fA0 = hero->f110;
        }
    }
    if ((hero->strafe_held != 0
         || (hero->f1AE0 == 1 && func_0048F878(0x28, 2, 0, (s32)hero->pad) != 0
             && func_00515718(hero) != 1 && func_00515718(hero) != 0xF))
        && hero->state != 0x10) {
        hero->f3B4 = 0;
    } else {
        hero->f3B4 += hero->time_step;
    }
    for (i = 0; i < 4; i++) {
        timer_tick(&hero->f2D84[i].w);
    }
    if (hero->state != 0x31 && hero->state != 0x18 && hero->state != 0x19 && hero->state != 0x1A
        && hero->f2FE != 0 && func_00524B88(hero, &hero->f130) < -0.0001f) {
        if (hero->f2C7C == 0x20 && func_L00_005A00F8() == 0) {
            vu0_q sum;
            vu0_q step;
            s32 count = 8;
            s32 j;
            s32 near;

            sum = vu0_zero();
            for (j = 0; j < count; j++) {
                s32 a = (hero->f2C78 - j + 31) % 32;
                s32 b = (hero->f2C78 - j + 30) % 32;
                step = sub_from(((vu0_q *)hero)[b + 0x26F], ((vu0_q *)hero)[a + 0x26F]);
                sum = vu0_add_xyz(sum, step);
            }
            sum = vu0_scale_xyz(sum, vu0_float_x(1.0f / count));
            near = length_sum(sum) < seconds_per_frame.rate * hero->time_step;
            if ((u8)near) {
                hero->f3C0++;
            } else {
                hero->f3C0 = 0;
            }
        }
    } else {
        hero->f3C0 = 0;
    }
    if ((hero->state == 0x78 || hero->state_type == 2 || hero->state_type == 4) && hero->f3C0 >= 0xF1 && hero->is_local != 0) {
        func_00519958(hero, 0);
    }
    hero_push_off_contact(hero);
    {
        vu0_q p[1];

        hero->fF0 = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F333333, 0));
        p[0] = vu0_turn4(hero->fF0, hero->f20);
        hero->fF0 = p[0];
        hero->fF0 = vu0_add_xyz(hero->fF0, hero->fA0);
    }
    if ((game_frame_count.v & 3) == 0) {
        hero->f2E24 = 10.625f;
        hero->f2E28 = 5.625f;
    }
    if (hero->f41C != 0) {
        hero->f2E24 = 127.5f;
        hero->f2E28 = 67.5f;
    }
    if (hero->f2CC < 4.0f) {
        hero->fE0 = hero->f280;
        func_005241C0(hero, &hero->fE0, &hero->fE0, -0.6f);
    } else {
        hero->fE0 = hero->fF0;
    }
    if (vu0_lane_z(hero->fA0) < 1.0f) {
        hero->f14->f3C(hero, 0x76, 1, 0, 1);
        func_00519958(hero, 0);
    }
}
