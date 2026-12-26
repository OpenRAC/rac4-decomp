#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char p0[0xD0];
    f32 fD0;
    char pD4[24];
} Type1;
extern Type1 hud_popups[];
/* Stores the float in the selected record. */
void hud_popup_message_set_timer(s32 index, f32 value)
{
    hud_popups[index].fD0 = value;
}
