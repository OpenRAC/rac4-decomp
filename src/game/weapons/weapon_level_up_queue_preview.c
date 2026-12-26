#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 weapon_preview_change_cooldown;
typedef struct {
    char p0[8];
    s16 f8;
    s16 fA;
} Type1;
extern Type1 menu_preview[];
/* Queues changed short selectors unless an update is already pending. */
void weapon_level_up_queue_preview(s32 a, s32 b)
{
    if (!weapon_preview_change_cooldown) {
        if (menu_preview[0].f8 != a || menu_preview[0].fA != b) {
            menu_preview[0].f8 = a;
            menu_preview[0].fA = b;
            weapon_preview_change_cooldown = 45;
        }
    }
}
