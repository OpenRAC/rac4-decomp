#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s16 max_health;
    u8 pad12[0x1E];
    s32 f30;
} PlayerProgress;

extern void hero_apply_max_health_gain();
extern void func_L00_005C97D8();
extern void func_L00_0061E560();
extern void func_L00_0066D468();
extern void xp_thresholds_and_max_health();
extern void xp_bar_update_ratio();
extern void xp_bar_refresh();
extern s32 is_multiplayer;
extern s32 is_offline_arena_level;
extern s32 game_frame_count;
extern s32 hero_level_health_gain[];
extern PlayerProgress player_progress_short[];

// Refresh the player's displayed counter from the shared state, reacting when it rises.
void hero_update_experience_level(u8 *player) {
    s32 value;

    if (is_multiplayer == 1) return;
    if ((game_frame_count & 0xF) == 1 && game_frame_count != 1) return;
    if (*(f32 *)(player + 0x2F24) != (f32)player_progress_short->max_health) {
        *(f32 *)(player + 0x2F24) = (f32)player_progress_short->max_health;
    }
    value = 10;
    xp_bar_update_ratio(player);
    xp_thresholds_and_max_health(player, player + 0x2FA4, player + 0x2FAC, &value);
    if (player_progress_short->max_health != value) {
        if (game_frame_count >= 11 && player_progress_short->max_health < value) {
            func_L00_005C97D8(0x2F8E, 0x664, 2);
            hero_apply_max_health_gain(player);
            if (is_multiplayer == 0 && is_offline_arena_level == 1) {
                hero_apply_max_health_gain(hero_level_health_gain[0]);
            }
            func_L00_0061E560(0, 0x25AE);
            func_L00_0066D468(6, 0, 0);
        }

        player_progress_short->max_health = value;
        *(f32 *)(player + 0x2F24) = (s16)value;
    }
    if (player_progress_short->f30 == 0) {
        xp_bar_refresh(player);
    }
}
