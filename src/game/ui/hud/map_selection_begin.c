#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad00[0x158];
    s32 f158;
    s32 f15C;
    s32 f160;
    s32 f164;
    s32 f168;
    u8 pad16C[4];
} Record;

extern Record map_views[];
extern void ui_state_set(void *record, s32 mode);

/* Starts a target selection on a player's map with the given kind, confirm callback, filter
   callback and data. */
void map_selection_begin(s32 player, s32 kind, s32 on_select, s32 filter, s32 d, s32 user_data)
{
    map_views[player].f158 = kind;
    map_views[player].f15C = on_select;
    map_views[player].f160 = filter;
    map_views[player].f164 = d;
    map_views[player].f168 = user_data;
    ui_state_set(&map_views[player], 3);
}
