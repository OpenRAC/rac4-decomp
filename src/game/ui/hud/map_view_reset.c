#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 unknown0[0x10];
    s32 pending;
    u8 unknown14[0x12C];
    f32 scale;
    u8 unknown144[8];
    s32 mask;
    u8 unknown150[8];
    s32 selected;
    s32 value15C;
    s32 value160;
    s32 value164;
    s32 value168;
    u8 tail[4];
} State;

typedef struct {
    f32 scale;
    f32 unknown4;
} Scale;

extern State map_views[];
extern const Scale map_view_zoom_scales[];
extern s32 gui_context_current(void);
extern void map_view_update(s32);
extern void map_build_ui(void);
extern s32 ui_player_get_layout(s32);
extern void ui_player_remove_flags(s32, s32);
extern void ui_state_set(void *, s32);

/* Resets the current player's map view and selection and takes lock 0x18. */
void map_view_reset(void)
{
    s32 player = gui_context_current();

    map_view_update(1);
    map_build_ui();
    map_views[player].pending = 0;
    map_views[player].selected = -1;
    map_views[player].value164 = 0;
    map_views[player].value168 = 0;
    map_views[player].value15C = 0;
    map_views[player].value160 = 0;
    map_views[player].scale = map_view_zoom_scales[ui_player_get_layout(player)].scale;
    map_views[player].mask = 0x3F;
    ui_player_remove_flags(player, 0x18);
    ui_state_set(&map_views[player], 0);
}
