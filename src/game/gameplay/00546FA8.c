/* cflags: -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    char _p0[0x64];
    s32 f64;
    char _p68[0x4CC - 0x68];
    f32 f4CC[10];
    f32 f4F4[10];
} Unk354630;

typedef struct {
    s32 f0;
    s32 f4;
    s32 pad8[2];
} Unk355180;

typedef struct {
    char _p0[0x218];
    s32 f218;
} Unk172160;

typedef struct {
    char _p0[0x1D];
    u8 f1D;
} Unk21DFF0;

extern Unk354630 match_stats;
extern s32 D_00355180[][4];
extern s32 *hero_list[];
extern Unk172160 online_session_state;
extern Unk21DFF0 *match_rules;

extern s32 func_00526470(void *);
extern void func_00546D90(s32);
extern f32 math_approach(f32 *value, f32 target, f32 step);

/* Adds up each player's hill time while he holds it, eases the shown value toward it and clamps
   both to the rules' limit. */
void func_00546FA8(void) {
    s32 player;
    f32 zero = 0.0f;
    f32 ms_per_second = 1000.0f;

    for (player = 0; player < 10; player++) {
        if (match_stats.f64 == 0) {
            if (hero_list[player] == 0) {
                continue;
            }
            if (func_00526470(hero_list[player]) != 0 && D_00355180[player][0] > 0) {
                match_stats.f4F4[player] += (f32)(online_session_state.f218 - D_00355180[player][1]) / ms_per_second;
                func_00546D90(player);
                D_00355180[player][1] = online_session_state.f218;
            }
        }
        if (hero_list[player] != 0) {
            if (match_stats.f64 != 0) {
                match_stats.f4F4[player] = match_stats.f4CC[player];
                D_00355180[player][0] = 0;
            } else {
                math_approach(&match_stats.f4CC[player], match_stats.f4F4[player], 1.0f / 60.0f);
            }
            if (match_rules->f1D != 0) {
                f32 limit = (f32)match_rules->f1D * 30.0f;

                match_stats.f4F4[player] = fmax_asm(fmin_asm(match_stats.f4F4[player], limit), zero);
                match_stats.f4CC[player] = fmax_asm(fmin_asm(match_stats.f4CC[player], limit), zero);
            }
        }
    }
}
