/* C adapted from OpenRAC/rac3-decomp func_L39_00692918. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    s32 f0;
    char pad[0x30];
    u8 f34;
} Net0;

typedef struct {
    char pad[0x3C];
    Net0 *clan_data;
} Session;

extern Session *mp_session_pal;

typedef struct {
      u8 pad0[0x1C];
      s32 challenger_id;
      s32 challenged_id;
      u8 pad24[0x19C];
      s32 challenge_id;
} Item;

typedef struct {
      s32 unk0;
      s32 count;
      Item **items;
} List;

typedef struct {
      s32 local_player_id;
      u8 pad4[0x4F4];
      u8 unk4F8;
      s32 current_list;
      u8 is_busy;
      s32 unk504;
      s32 revision;
      s32 unk50C;
      List lists[1];
} Net;

typedef struct Widget Widget;

typedef struct {
      u8 pad0[0x20];
      void (*set_state)(Widget *, s32, s32);
      u8 pad24[0x5C];
      void (*set_rows)(Widget *, s32, char **);
      u8 pad84[0x20];
      void (*set_selected)(Widget *, s32);
      s32 (*get_selected)(Widget *);
} WidgetVtbl;

struct Widget {
      s32 unk0;
      s32 unk4;
      u8 pad8[0x50];
      WidgetVtbl *vtbl;
};

typedef struct {
      u8 pad0[0xB4];
      Widget *unkB4;
      u8 padB8[0x260 - 0xB8];
      s32 sent_revision;
      u8 sent_dirty;
      u8 sent_loading;
      s32 sent_count;
      s32 sent_ids[16];
      char sent_names[16][0x10];
      u8 pad3AC[5];
      u8 unk3B1;
      u8 pad3B2[0x4FD - 0x3B2];
      u8 unk4FD;
} ChallengesScreen;

extern void mp_clan_request_challenges_ntsc();
extern char *mp_clan_find_by_id_ntsc();
extern void *libc_strcpy(void *, void *);
extern s32 libc_strlen(char *);
extern void text_from_utf8_n_mp_ntsc(char *, char *, s32);

/* Refreshes the first list on the challenges screen: when the data revision changes, lists up to
   16 entries whose field +0x1C is the local player, showing the other player's name and keeping
   the selection. */
void mp_challenges_sent_list_refresh(ChallengesScreen *screen) {
    char *names[16];
    char bufs[16][0x50];
    Net *data = (Net *)mp_session_pal->clan_data;
    List *entries;

    s32 count = (data->unk504 != 0) ? data->unk50C : 0;
    s32 selected_id;
    s32 selected_row;
    s32 i;
    s32 j;
    s32 old;
    s32 id;

    if (screen->sent_dirty == 1) {
        if (data->is_busy != 0) {
            return;
        }
        if (screen->sent_loading == 0 && screen->unk3B1 == 0 && screen->unk4FD == 0) {
            mp_clan_request_challenges_ntsc(data, 0, 0);
            screen->sent_loading = 1;
            screen->sent_revision = data->revision;
            screen->sent_dirty = 0;
        }
    }
    if (data->is_busy != 0) {
        return;
    }
    if (screen->sent_loading == 0) {
        return;
    }
    if (data->revision == screen->sent_revision) {
        return;
    }
    entries = 0;
    if (data->unk4F8 != 0 && data->current_list >= 0) {
        entries = &data->lists[data->current_list];
    }
    screen->sent_loading = 0;
    if (screen->sent_dirty == 1 && data->is_busy == 0) {
        mp_clan_request_challenges_ntsc(data, 0, 0);
        id = data->revision;
        screen->sent_revision = id;
        screen->sent_dirty = 0;
    }
    if (entries == 0) {
        return;
    }
    id = data->revision;
    if (id == screen->sent_revision) {
        return;
    }
    selected_id = -1;
    screen->sent_revision = id;
    count = entries->count;
    screen->sent_count = 0;
    selected_row = 0;
    old = screen->unkB4->vtbl->get_selected(screen->unkB4);
    if (old != -1) {
        selected_id = screen->sent_ids[old];
    }
    for (i = 0; i < count && screen->sent_count < 16; i++) {
        Item *item = entries->items[i];
        char *name;

        if (item->challenger_id == data->local_player_id) {
            screen->sent_ids[screen->sent_count] = item->challenge_id;
            name = mp_clan_find_by_id_ntsc(data, item->challenged_id, item->challenged_id);
            libc_strcpy(screen->sent_names[screen->sent_count], name + 0x20);
            names[screen->sent_count] = screen->sent_names[screen->sent_count];
            if (selected_id == screen->sent_ids[screen->sent_count]) {
                selected_row = screen->sent_count;
            }
            screen->sent_count++;
        }
    }
    for (j = 0; j < screen->sent_count; j++) {
        text_from_utf8_n_mp_ntsc(bufs[j], names[j], libc_strlen(names[j]));
        names[j] = bufs[j];
    }
    screen->unkB4->vtbl->set_rows(screen->unkB4, screen->sent_count, names);
    screen->unkB4->vtbl->set_selected(screen->unkB4, selected_row);
    if (screen->sent_count > 0) {
        if (screen->unkB4->unk4 < 4) {
            screen->unkB4->vtbl->set_state(screen->unkB4, 4, 0);
        }
    } else {
        if (screen->unkB4->unk4 >= 4) {
            screen->unkB4->vtbl->set_state(screen->unkB4, 3, 0);
        }
    }
}
