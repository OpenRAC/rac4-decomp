#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    int f0, flags;
    char pad[0x1398];
    int id;
    unsigned char changed, active;
} SkinMenu;
extern SkinMenu skin_menu[];
extern int is_online_game, D_0021EDD8;
extern void ui_play_sound(int);
/* In split screen, switches the skin screen to the given player when no swap is in progress, or
   plays the refusal sound when that player is already chosen. */
void skin_menu_select_player(int player)
{
    SkinMenu *p = skin_menu;
    if (!is_online_game && D_0021EDD8 == 1 && p->active) {
        if (p->id != player) {
            p->id = player;
            p->flags |= 3;
            p->changed = 1;
            p->active = 0;
            ui_play_sound(8);
        } else
            ui_play_sound(4);
    }
}
