/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/ui/widgets/mp_text_entry_set_keyboard_type.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x268];
    void *keyboard;
    u8 pad26C[0xD];
    u8 keyboard_type;
} MpTextEntryScreen;

struct Context;
extern struct Context *mp_menu_manager;
extern void mp_keyboard_set_basic_layout(void *, u8);

/* Sets the text entry screen's keyboard type, takes the menu's keyboard and applies the type to
   it. */
void mp_text_entry_set_keyboard_type(MpTextEntryScreen *screen, s32 keyboard_type)
{
    screen->keyboard_type = (u8)keyboard_type;
    screen->keyboard = *(void **)((u8 *)mp_menu_manager + 0xB4);
    mp_keyboard_set_basic_layout(screen->keyboard, screen->keyboard_type);
}
