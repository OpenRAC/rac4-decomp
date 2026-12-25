/* cflags: -mvu0-use-vf0-vf2 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x34];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    s32 vars;
} Moby;

typedef struct Hero Hero;

typedef struct {
    u8 pad00[0x3C];
    void (*set_state)(Hero *, s32, s32, s32, s32);
} HeroOps;

struct Hero {
    u8 pad0000[0x14];
    HeroOps *ops;
    u8 pad0018[0xA0 - 0x18];
    vu0_q position;
    u8 pad00B0[0x2662 - 0xB0];
    u8 f2662;
    u8 pad2663[0x2EF0 - 0x2663];
    Moby *moby;
};

typedef struct {
    u8 pad000[0x10];
    vu0_q position;
    vu0_q angle;
    u8 pad030[0x84 - 0x30];
    s16 moby_count;
    s16 has_start;
    u8 pad088[0xB4 - 0x88];
    s32 heap;
    u8 pad0B8[0xC0 - 0xB8];
    s32 red, green, blue;
    u8 pad0CC[4];
    f32 fog[4];
    u8 pad0E0[0x1F0 - 0xE0];
    Moby *mobys[1];
} State;

typedef struct {
    u8 pad00[0x10];
    s32 start;
} Memory;

typedef struct {
    u8 pad00[0xB0];
    f32 fB0;
} View;

typedef struct {
    u8 pad00[8];
    Moby *moby;
    s32 state;
    u8 pad10[0x10];
} Held;

extern State level_load_state;
extern Memory D_0023AC00;
extern View D_L01_0023FF40;
extern Held D_0023EF00;
extern Hero *hero_list[];
extern s32 *hero_count_ptr;
extern s32 D_002212E0[4];
extern s32 D_0023A960[];
extern u8 D_002215D0[8];
extern f32 D_002212D0;
extern f32 D_0021EE8C;
extern s32 D_L01_00222B70;
extern s32 D_002212F4;
extern u8 D_0022132C;
extern u8 D_0022132D;
extern u8 D_0022132E;
extern f32 D_00221330;
extern f32 D_00221334;
extern f32 D_00221338;
extern f32 D_0022133C;
extern s32 is_online_game;
extern s32 D_0021EE44;
extern void (*D_0021EE90)(s32);
extern s32 D_0021EE94;

extern void func_00449B28(s32, s32);
extern void voice_streams_stop_all(void *, s32, s32, s32, s32);
extern void func_004E58F8(void);
extern void func_004E8560(void);
extern void func_004E8448(void);
extern void func_004644A8(void);
extern void func_004E64B8(void);
extern void func_00447920(s32);
extern void func_004481E8(void);
extern void func_0046C6B0(Moby *);
extern void func_004E64E8(s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void func_00524BC0(Hero *);
extern void hero_teleport(Hero *, void *, void *, s32, s32, s32, s32, s32);
extern void func_0048FF78(Moby *, s32, s32);
extern void music_set_active_track_value(s32);

/* Starts a level over: sound, colors and fog as at the start, the state's mobys removed, the heroes put on the ground
 * and to the start position, the held moby let go and a waiting callback run. */
void func_004E6B38(void) {
    s32 i, j, k;

    if (D_002212D0 < 0.5f) {
        func_00449B28(8, 0);
    } else {
        func_00449B28(2, 0);
    }
    voice_streams_stop_all(D_002215D0, 0, 300, 0, 0);
    if (*hero_count_ptr >= 2) {
        func_004E58F8();
    }
    D_0023AC00.start = level_load_state.heap;
    func_004E8560();
    func_004E8448();
    func_004644A8();
    D_L01_00222B70 = 0;
    D_002212F4 = 0;
    for (i = 0; i < 4; i++) {
        D_002212E0[i] = 0;
        D_0021EE8C = 0.0f;
    }
    func_004E64B8();
    D_0022132C = level_load_state.red;
    D_0022132D = level_load_state.green;
    D_0022132E = level_load_state.blue;
    D_00221330 = level_load_state.fog[0];
    D_00221334 = level_load_state.fog[1];
    D_00221338 = level_load_state.fog[2];
    D_0022133C = level_load_state.fog[3];
    func_00447920(0);
    D_L01_0023FF40.fB0 = 0.62f;
    func_004481E8();
    for (j = 0; j < level_load_state.moby_count; j++) {
        Moby *moby = level_load_state.mobys[j];

        if (moby != 0) {
            moby->vars = 0;
            func_0046C6B0(moby);
            level_load_state.mobys[j] = 0;
        }
    }
    func_004E64E8(0);
    if (is_online_game == 0) {
        Hero *hero;

        for (k = 0, hero = hero_list[0]; k < 10; k++, hero = hero_list[k]) {
            if (hero != 0 && hero->moby != 0) {
                f32 lowest = 2.0f;
                f32 ground;

                hero->ops->set_state(hero, 0, 2, 0, 1);
                ground = collision_ground_height(hero->position, 0, 0, 0.5f, 32.0f);
                if (ground > lowest && __builtin_fabsf(vec_z(hero->position) - ground) < 4.5f) {
                    hero->position = vu0_set_z(hero->position, vu0_float_x(ground));
                }
                hero->f2662 = 0;
                func_00524BC0(hero);
                if (level_load_state.has_start != 0) {
                    f32 floor = collision_ground_height(level_load_state.position, 0, 0, 0.5f, 32.0f);

                    if (floor > 2.0f && __builtin_fabsf(vec_z(level_load_state.position) - floor) < 2.0f) {
                        level_load_state.position = vu0_set_z(level_load_state.position, vu0_float_x(floor));
                    }
                    hero_teleport(hero, &level_load_state.position, &level_load_state.angle, 0, 1, 1, 0, 1);
                }
            }
        }
    }
    if (D_0023EF00.moby != 0) {
        D_0023EF00.moby->flags &= ~1;
        if (D_0023EF00.moby != 0) {
            Moby *moby = D_0023EF00.moby;
            s32 state = D_0023EF00.state;

            D_0023EF00.moby = 0;
            D_0023EF00.state = 0;
            func_0048FF78(moby, state, 1);
        }
    }
    music_set_active_track_value(0x19);
    if (D_0021EE90 != 0 && D_0023A960[0] == 0 && D_0021EE44 != 2 && D_0021EE44 != 1) {
        D_0021EE90(D_0021EE94);
        D_0021EE90 = 0;
        D_0021EE94 = 0;
    }
}
