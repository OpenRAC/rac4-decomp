/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x4C];
    s32 (*f4C)(void *);
} Vt;

typedef struct {
    u8 pad00[0x14];
    Vt *vt;
    u8 pad18[0xB4 - 0x18];
    f32 fB4;
    f32 fB8;
    u8 padBC[0x266D - 0xBC];
    u8 f266D;
    u8 pad266E[0x2F04 - 0x266E];
    f32 f2F04;
    f32 f2F08;
    f32 f2F0C;
} Actor;

typedef union {
    vu0_q q;
    struct {
        f32 x, y, z, w;
    } v;
} Point;

typedef struct {
    u8 pad000[0x1F0];
    Point f1F0;
    u8 pad200[4];
    f32 f204;
    f32 f208;
    u8 pad20C[0x2B8 - 0x20C];
    Actor *driver;
    Actor *passenger;
    u8 pad2C0[0xC];
    s32 f2CC;
    u8 pad2D0[8];
    s32 f2D8;
    u8 pad2DC[0xC];
    f32 f2E8;
} Ride;

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x50];
    f32 f50;
    s32 f54;
    u8 pad058[0x8B - 0x58];
    u8 f8B;
    u8 pad08C[0x97 - 0x8C];
    u8 f97;
    u8 pad098[0x1C0 - 0x98];
    f32 f1C0;
    u8 pad1C4[0x1C];
    f32 f1E0;
    u8 pad1E4[0x2E0 - 0x1E4];
    Ride *ride;
    u8 pad2E4[0xE];
    s16 f2F2;
    Moby *f2F4;
    f32 f2F8;
    f32 f2FC;
    u8 pad300[0x20];
    s32 f320;
    f32 f324;
    f32 f328;
    u8 pad32C[0x20];
    u8 f34C;
    u8 f34D;
    u8 pad34E[2];
    s16 f350;
    s16 f352;
    u8 f354;
    u8 pad355;
    s16 f356;
    Moby *f358;
    u8 pad35C[0x3F8 - 0x35C];
    f32 f3F8;
} Vars;


struct Moby {
    u8 pad00[0x10];
    Point position;
    u8 f20;
    u8 pad21[0x13];
    u16 f34;
    u8 pad36[2];
    u64 f38;
    u8 pad40[0x27];
    u8 f67;
    u8 pad68[2];
    u16 f6A;
    u8 pad6C[0x3C];
    void (*fA8)(Moby *);
    Vars *vars;
};

typedef struct {
    u8 pad00[0x19];
    u8 f19;
} Voice;

typedef struct {
    u8 pad00[4];
    Voice *f4;
    u8 pad08[8];
    u8 f10;
    u8 pad11[0xB];
    Moby *f1C;
} Sound;

typedef struct {
    u16 count;
    u16 pad2;
    u32 time;
    u32 mask;
} Stat;

extern s32 func_00453568(void *);
extern Sound *sound_from_handle(s16);
extern void func_0045C598(s32, s32, void (*)(void));
extern s32 message_request(s16, s16, s16, s32, f32, f32, f32, f32);
extern s32 message_request_once(s16, s16, s32);
extern s32 text_get(s32);
extern void moby_delete(void *);
extern void moby_set_state(void *, s32, s32);
extern void func_004E1A58(Moby *, s32);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby(s32, s32, void *);
extern s32 func_L00_005A00F8(void);
extern void func_L00_0061E740(s32, s32, s32);
extern s32 func_L00_00629EA0(s32);
extern void func_L01_004E65F8(void);
extern void func_L01_004E7320(Moby *, Vars *);
extern s32 func_L01_004E77A8(Moby *, Vars *);
extern void func_L01_004E7800(Moby *, Vars *);
extern void func_L01_004E7A20(void *, s32);
extern s32 walker_has_driver(Moby *, Vars *);
extern s32 func_L01_004E7F78(Moby *, Vars *);
extern void func_L01_004E8148(Moby *, Vars *);
extern void func_L01_004E84F0(Moby *, Vars *);
extern void walker_driver_camera_update(Moby *, Vars *);
extern s32 func_L01_004E90D0(Moby *, Vars *);
extern s32 walker_has_gunner(Moby *, Vars *);
extern void func_L01_004E9290(Moby *, Vars *);
extern void func_L01_004E9458(Moby *, Vars *);
extern void func_L01_004E9A98(Moby *, Vars *, s32);
extern void func_L01_004EA598(Moby *, Vars *, s32);
extern void walker_reset(Moby *);
extern s32 func_L01_004EFC68(Moby *);
extern s32 func_L01_004EFD50(Moby *);
extern s32 func_L01_00593D50(void *, f32, f32, f32);
extern s32 func_L01_006B36F8(void *, s32, s32);

extern u8 D_00171D3D[];
extern Stat message_records[];
extern u32 D_0021DA70;
extern s32 game_state;
extern s32 current_level;
extern s32 D_0021E81C;
extern s32 D_0021E824, D_0021E828;
extern s32 D_0021F0A0;
extern u8 *hero_pointers[];

static inline void stat_add(s32 id) {
    Stat *s = &message_records[id];

    if (s->count < 0xFFFF) {
        s->count++;
    }
    if (D_0021DA70 > s->time) {
        s->time = D_0021DA70;
    }
    s->mask = s->mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

static inline s32 isPlaying(s16 id, Moby *moby) {
    s32 playing = 0;
    Sound *sound = sound_from_handle(id);

    if (sound != 0 && moby == sound->f1C) {
        playing = sound->f10 != 0;
    }
    return playing;
}

#define STOP_SOUND(id)                                                \
    {                                                                 \
        Sound *sound = func_00453EB0(id);                             \
        if (sound != 0 && moby == sound->f1C && sound->f10 != 0) {    \
            func_004E1AE8(id);                                        \
            id = -1;                                                  \
        }                                                             \
    }

/* Per-frame update of the vehicle: hints, its state, the riders' places and its sounds. */
void func_L01_004E6638(Moby *moby) {
    Vars *vars = moby->vars;
    Ride *ride;
    Actor *actor;
    s32 hits = 0;
    f32 heading;
    s32 i;
    u8 *hero;
    s32 turning;

    if (func_L00_005A00F8() == 0 && game_state != 2 && D_0021E81C == -1 && D_0021E824 != 1 && vars->ride != 0
        && vars->ride->driver != 0) {
        if (message_records[0x284].count == 0) {
            if (message_records[0x284].time == 0) {
                if (message_records[0x284].time < D_0021DA70) {
                    message_records[0x284].time = D_0021DA70;
                }
            } else if (D_0021DA70 - message_records[0x284].time >= 0x1F) {
                if (message_records[0x284].time < D_0021DA70) {
                    message_records[0x284].time = D_0021DA70;
                }
                D_0021F0A0 = 1;
                if (D_0021E824 == 0 && D_0021E828 == 1) {
                    func_0045C598(0x326D, 2, func_L01_004E65F8);
                } else {
                    func_0045C598(0x326C, 2, func_L01_004E65F8);
                }
                stat_add(0x284);
                hero = hero_pointers[0];
                for (i = 0; i < 10;) {
                    if (hero != 0) {
                        *(s16 *)(hero + 0x3BA) = 0x1E;
                    }
                    i++;
                    hero = hero_pointers[i];
                }
            }
        }
    }
    if (!(D_0021E824 == 0 && D_0021E828 == 1) && D_0021E824 != 1 && vars->ride != 0 && vars->ride->driver != 0) {
        if (message_records[0x288].count == 0) {
            stat_add(0x288);
        }
        if (message_records[0x288].count < 3 && D_0021DA70 - message_records[0x288].time >= 0x4B1) {
            message_request(0x2911, 0x288, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
            message_records[0x288].count = 0;
        }
    } else if (D_0021E824 == 0 && D_0021E828 == 1 && vars->ride != 0 && vars->ride->driver != 0) {
        if (message_records[0x6ED].count == 0) {
            stat_add(0x6ED);
        }
        if (message_records[0x6ED].count < 3 && D_0021DA70 - message_records[0x6ED].time >= 0x4B1) {
            message_request(0x3130, 0x6ED, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
            message_records[0x6ED].count = 0;
        }
    }
    if (moby->f20 == 0) {
        func_L01_004E7320(moby, vars);
        return;
    }
    if (moby->f20 == 7) {
        if (func_L01_006B36F8(moby, vars->f354 == 0xFF, 0) == 0) {
            return;
        }
        moby_set_state(moby, 2, -1);
    }
    if (vars->f8B == 1) {
        func_L01_004E7A20(moby, 0);
        if (D_0021E824 == 1) {
            moby->f67 = 8;
            vars->f8B = 0;
        } else {
            moby_delete(moby);
        }
        return;
    }
    ride = vars->ride;
    if (ride != 0) {
        vars->f50 = ride->f2E8;
    }
    if (moby == 0 || moby->f20 == 0xFE || moby->f20 == 0xFD) {
        func_L01_004E7A20(moby, 0);
        moby->f34 |= 2;
        return;
    }
    if (moby->f67 == 9 && vars->f34C == 0) {
        sound_play_moby(4, 0, moby);
        vars->f34C = 1;
    }
    if (ride != 0 && (actor = ride->driver) != 0 && vars->f50 < (f32)(vars->f54 / 2)) {
        if (D_0021E824 != 1) {
            message_request_once(0x2FA0, 0x675, 2);
            if (current_level == 6) {
                message_request_once(0x290D, 0x285, 2);
            }
        } else if (D_00171D3D[0] != 0 && vars->f50 > 0.0f && actor->f266D != 0) {
            if (func_L00_00629EA0(actor->vt->f4C(actor)) & 0x20) {
                if (message_records[0x7DF].count == 0) {
                    func_L00_0061E740(actor->vt->f4C(actor), text_get(0x339B), 0xB4);
                    if (message_records[0x7DF].count < 0xFFFF) {
                        message_records[0x7DF].count++;
                    }
                }
            }
        }
    }
    if (moby->f67 == 0xA) {
        func_L01_004E7A20(moby, 1);
        if (vars->f34D != 0) {
            return;
        }
        if (vars->f358 != 0) {
            vars->f358->f38 = moby->f38;
            vars->f358->f20 = 2;
            vars->f358->f34 &= 0xFFFD;
        }
        STOP_SOUND(vars->f350);
        STOP_SOUND(vars->f352);
        func_004E1A58(moby, 0);
        sound_play_moby(5, 0, moby);
        vars->f34D = 1;
        return;
    }
    if (moby->f67 != 9 && ride->f2E8 <= 0.0f) {
        vars->f97 = 1;
        return;
    }
    if (vars->f320 != 0) {
        ride->f2CC = 0;
    }
    if (func_L01_004E77A8(moby, vars) == 0) {
        return;
    }
    if (moby->f67 == 7 || moby->f67 == 8) {
        return;
    }
    heading = vars->f2F8;
    switch (moby->f20) {
    case 1:
        walker_reset(moby);
        if (vars->f354 != 0) {
            moby_set_state(moby, 7, -1);
            break;
        }
    case 2:
        if (walker_has_driver(moby, vars) != 0) {
            func_L01_004E8148(moby, vars);
        }
        func_L01_004E9290(moby, vars);
        if (walker_has_gunner(moby, vars) != 0) {
            func_L01_004E9458(moby, vars);
            hits = func_L01_004E90D0(moby, vars);
            func_L01_004EA598(moby, vars, hits);
        }
        break;
    case 3:
        if (func_L01_004E7F78(moby, vars) != 0) {
            func_L01_004E84F0(moby, vars);
        } else if (func_00453568(&vars->f2F2) != 0) {
            moby_set_state(moby, 6, -1);
        }
        func_L01_004E9290(moby, vars);
        func_L01_004E7800(moby, vars);
        walker_driver_camera_update(moby, vars);
        if (walker_has_gunner(moby, vars) != 0) {
            func_L01_004E9458(moby, vars);
        }
        break;
    case 4:
        if (walker_has_driver(moby, vars) != 0) {
            func_L01_004E8148(moby, vars);
        } else if (vars->f2F4 == 0 || func_L01_004EFC68(vars->f2F4) == 0) {
            moby_set_state(moby, 5, -1);
        }
        func_L01_004E9290(moby, vars);
        func_L01_004E7800(moby, vars);
        if (walker_has_gunner(moby, vars) != 0) {
            func_L01_004E9458(moby, vars);
            hits = func_L01_004E90D0(moby, vars);
            func_L01_004EA598(moby, vars, hits);
        }
        break;
    case 5:
        if (walker_has_driver(moby, vars) != 0) {
            func_L01_004E8148(moby, vars);
        } else if (vars->f2F4 == 0 || func_L01_004EFD50(vars->f2F4) != 0) {
            moby_set_state(moby, 2, -1);
        } else if (moby->f6A < 0xFFF8) {
            moby->f6A++;
        }
        func_L01_004E9290(moby, vars);
        func_L01_004E7800(moby, vars);
        if (walker_has_gunner(moby, vars) != 0) {
            func_L01_004E9458(moby, vars);
            hits = func_L01_004E90D0(moby, vars);
            func_L01_004EA598(moby, vars, hits);
        }
        break;
    case 6:
        if (func_L01_004E7F78(moby, vars) != 0) {
            func_L01_004E84F0(moby, vars);
            hits = 0;
        } else {
            hits = func_L01_004E90D0(moby, vars);
        }
        func_L01_004E9290(moby, vars);
        func_L01_004E7800(moby, vars);
        func_L01_004E9A98(moby, vars, hits);
        func_L01_004EA598(moby, vars, hits);
        walker_driver_camera_update(moby, vars);
        if (walker_has_gunner(moby, vars) != 0) {
            func_L01_004E9458(moby, vars);
        }
        break;
    }
    if (ride->f2D8 & 4) {
        if (ride->driver != 0 && ride->driver->f266D != 0) {
            ride->driver->f2F04 = vu0_lane_x(moby->position.q);
            ride->driver->f2F08 = vu0_lane_y(moby->position.q);
            ride->driver->f2F0C = vu0_lane_z(moby->position.q);
            ride->driver->fB4 = vars->f1E0;
            ride->driver->fB8 = vars->f1C0;
        }
        if (ride->passenger != 0 && ride->passenger->f266D != 0) {
            ride->passenger->f2F04 = vu0_lane_x(moby->position.q);
            ride->passenger->f2F08 = vu0_lane_y(moby->position.q);
            ride->passenger->f2F0C = vu0_lane_z(moby->position.q);
            ride->passenger->fB4 = vars->f328;
            ride->passenger->fB8 = vars->f324;
        }
        ride->f1F0 = vars->f2F4 != 0 ? vars->f2F4->position : moby->position;
        if (ride->driver != 0) {
            ride->f204 = vars->f1E0;
            ride->f208 = vars->f1C0;
        } else {
            ride->f204 = vars->f2FC;
            ride->f208 = vars->f2F8;
        }
    }
    turning = heading != vars->f2F8 || (vars->f2F4 != 0 && vars->f2F4->vars->f3F8 != 0.0f);
    if (turning) {
        if (!isPlaying(vars->f350, moby)) {
            vars->f350 = sound_play_moby(6, 4, moby);
        }
    } else {
        STOP_SOUND(vars->f350);
    }
    if (hits & 0x200) {
        if (!isPlaying(vars->f356, moby)) {
            if (vars->ride->driver->f266D != 0) {
                Sound *sound;

                vars->f356 = sound_play_moby(0xB, 0x24, moby);
                sound = sound_from_handle(vars->f356);
                if (sound != 0 && sound->f4 != 0) {
                    sound->f4->f19 |= 0x10;
                }
            } else {
                vars->f356 = sound_play_moby(0xB, 4, moby);
            }
        }
    } else {
        sound_stop_handle(vars->f356);
    }
    if (vars->f2F4 != 0) {
        vars->f2F4->fA8(vars->f2F4);
        return;
    }
    func_L01_00593D50(moby, 24.0f, -1.0f, 0.0f);
    if (vars->f358 != 0) {
        vars->f358->f38 = moby->f38;
    }
}
