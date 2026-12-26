#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u32 unk00;
    s32 value;
    u8 pad08[0x34];
} UiMenuContext;

extern UiMenuContext ui_menu_states[];

/* Returns the current menu page of a context. */
s32 ui_menu_get_page(s32 context)
{
    return ui_menu_states[context].value;
}
