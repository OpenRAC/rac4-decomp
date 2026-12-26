/* cflags: -mno-split-addresses */
#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_search_screen.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x1C];
    s32 id;
    char name[0x20];
    s32 f40;
} Entry;

typedef struct {
    s32 f00;
    s32 count;
    Entry **entries;
} List;

typedef struct {
    u8 enabled;
    u8 pad01[3];
    s32 index;
    u8 pad08[8];
    s32 generation;
    u8 pad14[0x14];
    List lists[2];
} Profile;

extern s32 game_room_has_player(void *unused, s32 value);
extern char *libc_strncpy(char *, const char *, u32);

void player_picker_menu_refresh_online_friends(SearchScreen *screen)
{
    Profile *profile = *(Profile **)((u8 *)mp_session_pal + 0x38);
    List *list = NULL;

    if (profile->enabled && profile->index >= 0) {
        list = &profile->lists[profile->index];
    }

    if (screen->hide) {
        screen->count = 0;
    } else if (list != NULL && profile->generation != screen->generation) {
        s32 i = 0;
        s32 count = 0;
        s32 limit;

        screen->generation = profile->generation;
        {
            s32 available = list->count;
            s32 fits = available < 65;
            limit = 64;
            if (fits)
                limit = available;
        }
        screen->count = limit;
        if (limit > 0) {
            u8 *output = (u8 *)screen + 0x738;
            do {
                Entry *entry = list->entries[i];
                if (!game_room_has_player(screen, entry->id) && entry->f40 != 0) {
                    libc_strncpy(*(char **)output, entry->name, 14);
                    ++count;
                    (*(char **)output)[14] = 0;
                    *(s32 *)(output - 0x4C0) = entry->id;
                    output += 4;
                }
                ++i;
            } while (i < screen->count);
        }
        screen->count = count;
    }
}
