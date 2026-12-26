#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void streamed_texture_bank_switch(s16);
extern void hud_moby_delete_all(void);
extern s16 player_skin_class_id_view[];
#define D_00171B52 (D_00171B52_[0])

// Calls `streamed_texture_bank_switch` with the halfword `player_skin_class_id`, then calls `hud_moby_delete_all`.
void item_select_release_models(void) {
    streamed_texture_bank_switch(player_skin_class_id);
    hud_moby_delete_all();
}
