#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "pal/multiplayer_search_screen.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Type2 Type2;

typedef struct {
    u8 pad00[0x2C];
    void (*f2C)(Type2 *, f32, f32);
} Type2Methods;

struct Type2 {
    u8 pad00[0x58];
    Type2Methods *f58;
    u8 pad5C[0x204];
    f32 f260;
    f32 f264;
};

typedef struct {
    u8 pad00[0x48];
    s32 f48;
} Type3;

extern const char player_picker_blank_title[];
extern u32 libc_strlen(const char *);
extern const char *text_get(s32);
extern s32 libc_sprintf(s8 *, s8 *, ...);
extern Type3 *mp_player_lookup_find_by_name(void *, const char *);
extern void player_picker_menu_set_player(void *, s32, const char *);

/* Asks the player to type a name, looks the player up and selects them; shows a popup when no
   player of that name is found. */
void player_picker_menu_enter_name(SearchScreen *screen)
{
    f32 reset = -1.0f;
    Type2 *input;
    s32 result;
    struct Context *context;
    char name[16];
    char message[80];

    screen->f58->f140(screen);
    name[0] = 0;
    input = *(Type2 **)((u8 *)mp_menu_manager + 0x100);
    if (screen->fE64 != reset)
        input->f58->f2C(input, screen->fE64, screen->fE68);

    context = mp_menu_manager;
    result = mp_menu_show_text_entry(context, player_picker_blank_title, name, 0, 15, 0, 0, mp_lobby_must_abort, 1);
    input->f264 = reset;
    input->f260 = reset;

    if (result != 2 && libc_strlen(name) != 0) {
        Type3 *match = mp_player_lookup_find_by_name(*(void **)((u8 *)mp_session_pal + 0x5C), name);
        if (match != NULL && match->f48 >= 0) {
            player_picker_menu_set_player(screen, match->f48, name);
        } else {
            libc_sprintf((s8 *)message, (s8 *)text_get(0x1175), name);
            mp_menu_show_message_box_pal(mp_menu_manager, (s32)player_picker_blank_title, (s32)message, 4, mp_lobby_must_abort, 0, 0.6f, 0);
        }
    }
}
