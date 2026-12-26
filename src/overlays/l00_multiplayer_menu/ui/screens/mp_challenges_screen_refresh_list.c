/* cflags: -mvu0-use-vf0-vf11 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    char pad[0x30];
    u8 f34;
} Net0;

typedef struct {
    char pad[0x3C];
    Net0 *clans;
} Session;

extern Session *mp_session;

typedef struct {
      u8 pad0[0x1C];
      s32 unk1C;
      s32 recipient_id;
      u8 pad24[0x19C];
      s32 challenge_id;
} Item;

typedef struct {
      s32 unk0;
      s32 count;
      Item **items;
} List;

typedef struct {
      s32 player_id;
      u8 pad4[0x4F4];
      u8 is_valid;
      s32 list_index;
      u8 unk500;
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
      void (*set_lines)(Widget *, s32, char **);
      u8 pad84[0x20];
      void (*set_cursor)(Widget *, s32);
      s32 (*get_cursor)(Widget *);
} WidgetVtbl;

struct Widget {
      s32 unk0;
      s32 state;
      u8 pad8[0x50];
      WidgetVtbl *vtbl;
};

typedef struct {
    u8 pad0[0xC4];
    Widget *list;
    u8 padC8[0x265 - 0xC8];
    u8 f265;
    u8 pad266[0x3B1 - 0x266];
    u8 f3B1;
    u8 pad3B2[0x4F8 - 0x3B2];
    s32 serial;
    u8 dirty;
    u8 waiting;
    s32 count;
    s32 ids[16];
    char names[16][0xC8];
    u8 incoming[16];
    s32 challengers[16];
    s32 contacts[16];
    char contactNames[16][0xF];
} MpChallengesScreen;

typedef struct {
    char pad0[0x20];
    char name[0x20];
    s32 f40;
    char contact_name[0x20];
} Info;

extern void mp_clan_request_challenges();
extern char *mp_clan_find_by_id();
extern void *libc_strcpy(void *, void *);
extern s32 libc_strlen(char *);
extern void text_from_utf8_n_mp(char *, char *, s32);

/* Keeps the menu's list of challenges up to date: asks for a new list when one is wanted, and once it has arrived
 * copies up to 16 entries (id, name, direction, contact), keeps the old selection and fills the list widget. */
void mp_challenges_screen_refresh_list(MpChallengesScreen *menu) {
    char *names[16];
    char bufs[16][0x50];
    Net *net = (Net *)mp_session->clans;
    List *list;
    s32 cur;
    s32 sel;
    s32 i;
    s32 old;
    s32 j;
    s32 serial;

    if (menu->dirty == 1) {
        if (net->unk500) {
            return;
        }
        if (!menu->f265 && !menu->f3B1 && !menu->waiting) {
            mp_clan_request_challenges(net, 0, 1);
            menu->waiting = 1;
            serial = net->revision;
            menu->dirty = 0;
            menu->serial = serial;
        }
    }
    if (net->unk500 == 0 && menu->waiting != 0 && net->revision != menu->serial) {
        list = 0;
        if (net->is_valid && net->list_index >= 0) {
            list = &net->lists[net->list_index];
        }
        menu->waiting = 0;
        if (list && net->revision != menu->serial) {
            menu->serial = net->revision;
            menu->count = list->count;
            if (menu->count > 16) {
                menu->count = 16;
            }
            cur = -1;
            sel = 0;
            old = menu->list->vtbl->get_cursor(menu->list);
            if (old != -1) {
                cur = menu->ids[old];
            }
            for (i = 0; i < menu->count; i++) {
                Item *item = list->items[i];

                menu->ids[i] = item->challenge_id;
                if (item->recipient_id == net->player_id) {
                    Info *other = (Info *)mp_clan_find_by_id(net, item->unk1C, item->unk1C);
                    libc_strcpy(menu->names[i], other->name);
                    menu->incoming[i] = 0;
                    names[i] = menu->names[i];
                    menu->contacts[i] = other->f40;
                    libc_strcpy(menu->contactNames[i], other->contact_name);
                } else {
                    Info *other = (Info *)mp_clan_find_by_id(net, item->recipient_id, item->recipient_id);
                    libc_strcpy(menu->names[i], other->name);
                    names[i] = menu->names[i];
                    menu->incoming[i] = 1;
                    menu->challengers[i] = item->recipient_id;
                    menu->contacts[i] = other->f40;
                    libc_strcpy(menu->contactNames[i], other->contact_name);
                }
                if (cur == menu->ids[i]) {
                    sel = i;
                }
            }
            for (j = 0; j < menu->count; j++) {
                text_from_utf8_n_mp(bufs[j], names[j], libc_strlen(names[j]));
                names[j] = bufs[j];
            }
            menu->list->vtbl->set_lines(menu->list, menu->count, names);
            menu->list->vtbl->set_cursor(menu->list, sel);
            if (menu->count > 0) {
                if (menu->list->state < 4) {
                    menu->list->vtbl->set_state(menu->list, 4, 0);
                }
            } else {
                if (menu->list->state >= 4) {
                    menu->list->vtbl->set_state(menu->list, 3, 0);
                }
            }
        }
    }
}
