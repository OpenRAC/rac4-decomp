#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 prefix[0x26E4];
    const void *config;
} Player;
typedef struct {
    u8 prefix[0x8C];
    s32 row;
    u8 tail[0x28];
} State;
extern State quick_select_pal[];
extern s32 quick_select_sector_slots[];
extern u8 quick_select_page_items[];
extern s32 gui_context_current_pal(void);
extern Player *local_hero_get_pal(s32);
extern f32 hero_get_stick_angle(const Player *);
extern s32 quick_select_angle_to_slot(f32);
extern u32 weapon_is_owned(const void *, s32);
s32 quick_select_get_stick_sector(void)
{
    s32 index = gui_context_current_pal();
    State *state = (State *)((u32)quick_select_pal + (u32)index * 0xB8);
    Player *player = local_hero_get_pal(index);
    f32 angle = hero_get_stick_angle(player);
    s32 direction;
    s32 test;
    if (angle != 360.0f) {
        direction = quick_select_angle_to_slot(angle);
        {
            s32 row = state->row;
            s32 column = *(s32 *)((u32)direction * 4 + (u32)quick_select_sector_slots);
            s32 *values = (s32 *)((u32)quick_select_page_items + (u32)row * 32);
            test = *(s32 *)((u32)values + (u32)column * 4);
        }
        if (!test || !(weapon_is_owned(player->config, test) & 255))
            goto fallback;
    } else {
    fallback:
        direction = 4;
    }
    return direction;
}
