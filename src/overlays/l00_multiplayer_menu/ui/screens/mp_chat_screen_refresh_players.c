/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { s32 words[35]; } Details;

typedef struct PlayerEntry {
    u8 pad0[0x1C];
    s32 player_id;
    char name[32];
    Details details;
} PlayerEntry;

typedef struct PlayerGroup {
    u8 pad0[4];
    s32 count;
    PlayerEntry **entries;
} PlayerGroup;

typedef struct PlayerList {
    u8 x0;
    u8 pad1[3];
    s32 front_group;
    u8 pad8[0x28 - 8];
    PlayerGroup grp[1];
} PlayerList;

typedef struct Channels {
    u8 pad0[0x15D];
    u8 busy;
    u8 pad15E[0x164 - 0x15E];
    s32 revision;
    u8 pad168[8];
    s32 index;
    u8 pad174[4];
    PlayerGroup grp[1];
} Channels;

typedef struct MpSession {
    u8 pad0[0x38];
    PlayerList *friends;
    u8 pad3C[0x60 - 0x3C];
    Channels *channels;
} MpSession;

typedef struct Widget Widget;
typedef struct {
    u8 pad0[0x24];
    void (*notify_state)(Widget *, s32, s32);
    u8 pad28[0x80 - 0x28];
    void (*set_lines)(Widget *, s32, char **);
    u8 pad84[0xA4 - 0x84];
    void (*set_selected)(Widget *, s32);
    s32 (*get_selected)(Widget *);
    u8 padAC[0xF4 - 0xAC];
    char *(*get_text)(Widget *);
    u8 padF8[0x120 - 0xF8];
    f32 (*get_scale)(Widget *);
} WidgetMethods;
struct Widget {
    u8 pad0[0x58];
    WidgetMethods *vtable;
};

extern void *mp_session;
extern char mp_chat_player_count_title_format[];
extern char mp_chat_player_labels[][64];
extern char mp_chat_player_name_texts[][64];
extern char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 libc_strlen(const char *);
extern void text_from_utf8_n_mp(char *, const char *, s32);
extern f32 gui_element_get_width_level(s32);
extern void text_copy_truncated(char *, const char *, s32, f32, f32, f32);
extern s32 mp_channel_request_players(Channels *);
extern void mp_city_swap_player_names(char **, char **);
extern void mp_city_swap_player_ids(s32 *, s32 *);
extern void mp_city_swap_players(Details *, Details *);


typedef struct {
    u8 pad00[0xC0];
    Widget *heading;
    u8 padC4[0xD0 - 0xC4];
    Widget *list;
    u8 padD4[0x240 - 0xD4];
    s32 mask;
    u8 pad244[0x1C];
    u8 pending;
    u8 pad261[3];
    s32 state;
    s32 revision;
    s32 count;
    s32 ids[64];
    Details details[64];
} Menu;

/* Returns the current group of l, or NULL when there is none. */
static inline PlayerGroup *current_group(PlayerList *l) {
    PlayerGroup *g = NULL;

    if (l->x0 && l->front_group >= 0) {
        g = &l->grp[l->front_group];
    }
    return g;
}

/* Returns 1 when the current group of l holds the player id. */
static inline u8 has_id(PlayerList *l, s32 id) {
    s32 found = 0;
    PlayerGroup *g = current_group(l);
    s32 k;

    if (g != NULL) {
        for (k = 0; k < g->count; k++) {
            if (g->entries[k]->player_id == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* When the channel data changes, rebuilds the player list with friends moved to the front and
   the selected player kept, and updates the heading with the player count. */
void mp_chat_screen_refresh_players(Menu *screen) {
    char *names[224];
    char *labels[224];
    PlayerGroup *g = NULL;
    Channels *channel = ((MpSession *)mp_session)->channels;
    PlayerList *friends;
    s32 current;
    s32 selected;
    s32 i, j, k, row, other;
    char *title;

    if (channel->index >= 0)
        g = &channel->grp[channel->index];
    friends = ((MpSession *)mp_session)->friends;
    if (screen->pending == 1 && !channel->busy && !screen->state) {
        mp_channel_request_players(channel);
        screen->revision = channel->revision;
        screen->pending = 0;
    }
    if (g == NULL || channel->revision == screen->revision)
        return;
    title = screen->heading->vtable->get_text(screen->heading);
    libc_sprintf(title, mp_chat_player_count_title_format, text_get(0x1005), g->count);
    screen->revision = channel->revision;
    screen->count = g->count;
    if (screen->count > 224) screen->count = 224;
    {
        s32 pick = screen->list->vtable->get_selected(screen->list);

        current = -1;
        if (pick != -1) current = screen->ids[pick];
    }
    selected = 0;
    for (j = 0; j < screen->count && j < 64; j++) {
        PlayerEntry *it = g->entries[j];
        names[j] = it->name;
        screen->ids[j] = it->player_id;
        screen->details[j] = it->details;
        if (current == it->player_id) selected = j;
    }
    other = 0;
    for (i = 0; i < screen->count && i < 64; i++) {
        if (has_id(friends, screen->ids[i])) {
            mp_city_swap_player_names(&names[other], &names[i]);
            mp_city_swap_player_ids(&screen->ids[other], &screen->ids[i]);
            mp_city_swap_players(&screen->details[other], &screen->details[i]);
            other++;
        }
    }
    for (k = 223; k >= 0; k--) labels[k] = mp_chat_player_labels[k];
    for (row = 0; row < screen->count; row++) {
        f32 scale, width;

        text_from_utf8_n_mp(mp_chat_player_name_texts[row], names[row], libc_strlen(names[row]));
        scale = screen->list->vtable->get_scale(screen->list);
        width = gui_element_get_width_level(screen->mask | 0x18);
        text_copy_truncated(mp_chat_player_labels[row], mp_chat_player_name_texts[row], 0, scale, width, 0.95f);
    }
    screen->list->vtable->set_lines(screen->list, screen->count, labels);
    screen->list->vtable->set_selected(screen->list, selected);
    if (screen->count > 0)
        screen->list->vtable->notify_state(screen->list, 4, 0);
    else
        screen->list->vtable->notify_state(screen->list, 3, 0);
}
