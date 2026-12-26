#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct TextEntry TextEntry;
typedef struct {
    u8 pad0[0xF4];
    const char *(*get_text)(TextEntry *);
} TextEntryMethods;

struct TextEntry {
    u8 pad0[4];
    s32 mode;
    u8 pad8[0x50];
    const TextEntryMethods *methods;
};

typedef struct {
    u8 pad0[0xB8];
    TextEntry *entry;
    u8 padBC[0x1A8];
    u8 pending;
    u8 pad265[7];
    s32 id;
} ActionScreen;

extern char mp_clan_message_entry_title[];
extern s32 mp_clan_message_screen_check_forced_exit(u8 *screen);
extern void mp_clan_message_screen_refresh(u8 *screen);
extern s32 mp_screen_input_selected_widget(PalMultiplayerMenu *menu, s32 action);
extern char *libc_strncpy(char *destination, const char *source, u32 length);
extern u32 libc_strlen(const char *string);
extern s32 mp_clan_delete_message(u8 *profile, s32 id);
extern s32 mp_clan_edit_message(u8 *profile, s32 id, char *name);
extern s32 mp_clan_post_message(u8 *profile, char *name);

s32 mp_clan_message_screen_update(ActionScreen *screen, s32 action)
{
    u8 *profile = *(u8 **)((u8 *)mp_session_pal + 0x3C);
    TextEntry *entry;
    struct Context *context;
    const char *prompt;
    char name[200];

    if (mp_clan_message_screen_check_forced_exit((u8 *)screen)) {
        return 1;
    }
    mp_clan_message_screen_refresh((u8 *)screen);
    if (mp_screen_input_selected_widget((PalMultiplayerMenu *)screen, action)) {
        return 1;
    }
    if (!profile[0x30] || screen->pending || action != 6) {
        return 0;
    }

    entry = screen->entry;
    if (entry->mode != 3) {
        libc_strncpy(name, entry->methods->get_text(entry), sizeof(name));
        name[sizeof(name) - 1] = 0;
        if (screen->id < 0) {
            name[0] = 0;
        }
    } else {
        name[0] = 0;
    }

    context = mp_menu_manager;
    prompt = mp_clan_message_entry_title;
    if (mp_menu_show_text_entry(context, prompt, name, 0, sizeof(name), 0, 0, 0, 1) != 2) {
        if (libc_strlen(name) == 0) {
            mp_clan_delete_message(profile, screen->id);
        } else if (screen->id > 0) {
            mp_clan_edit_message(profile, screen->id, name);
        } else {
            mp_clan_post_message(profile, name);
        }
    }

    screen->pending = 1;
    return 1;
}
