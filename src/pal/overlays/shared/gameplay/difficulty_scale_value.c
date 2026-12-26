#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x1C];
    f32 value_factor;
    u8 pad20[4];
} DifficultyRow;

extern s32 D_0021E8A4;
extern s32 coop_campaign_active;
extern s32 game_difficulty;
extern u8 D_00171E60[];
extern DifficultyRow difficulty_scaling_table[];
extern s32 hero_is_in_hover_ship(s32);

/* Returns a per-difficulty factor times the argument, reduced to 0.75 of it in some one- or
   two-player modes where a check of the player passes. */
f32 difficulty_scale_value(f32 scale) {
    f32 mult = 1.0f;

    if (D_0021E8A4 == 0) {
        if ((coop_campaign_active == 0 && (D_00171E60[0] == 0 || hero_is_in_hover_ship(0) != 0))
            || (D_0021E8A4 == 0 && coop_campaign_active == 1
                && (*(u16 *)D_00171E60 == 0 || hero_is_in_hover_ship(0) != 0 || hero_is_in_hover_ship(1) != 0))) {
            mult = 0.75f;
        }
    }
    return difficulty_scaling_table[game_difficulty].value_factor * scale * mult;
}
