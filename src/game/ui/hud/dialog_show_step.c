#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 text;
    u16 flags;
    s16 next;
    s16 type;
    s16 arg;
    s16 yes;
    s16 no;
    u16 flags2;
    u8 pad12[0x1C - 0x12];
} DialogEntry;

typedef struct {
    u8 pad0[4];
    s16 prev;
    u8 pad6[2];
    u8 sound;
    u8 pad9[0x36 - 9];
    s16 cur;
    s32 time;
    DialogEntry *entries;
} Dialog;

typedef struct {
    u8 pad0[8];
    void *owner;
    Dialog *menu;
    u8 pad10[4];
    s32 text;
} Talk;

typedef struct {
    char *s[6];
} Names;

extern s32 game_frame_count[1];
extern Talk dialog_state_short;
extern s32 dialog_current_text_id[];
extern Names D_003D0FE0;
extern char dialog_price_placeholder[];
extern char dialog_price_format[];
extern u8 language_setting[];
extern u8 D_00171D08[];
extern u8 D_00171D20[];
extern s32 player_progress[];

extern void game_state_request(s32, s32, s32, s32, s32);
extern char *text_get(s32);
extern char *libc_strcpy();
extern char *libc_strstr();
extern u8 *weapon_def_get(s32, s32);
extern s32 libc_sprintf();

static inline s32 entry_check(DialogEntry *e) {
    s32 r;

    switch (e->type) {
    case 1:
        r = *(s32 *)(weapon_def_get(e->arg, 0) + 0x50);
        return !(player_progress[0] < r);
    case 2:
        return D_00171D08[e->arg] != 0;
    case 3:
        r = 0;
        if (D_00171D08[e->arg] != 0) {
            r = D_00171D20[e->arg] == 0;
        }
        return r;
    }
    return 0;
}

/* Shows the dialog's current entry, moving to the next one first when advance is set, and
   formats its text. An entry with a condition (enough bolts for a price, item owned) then jumps
   to its yes or no entry. */
void dialog_show_step(void *owner, Dialog *dialog, s32 advance) {
    char buf[0x100];
    Names names;
    char num[0x20];
    DialogEntry *entry;
    DialogEntry *entries;
    s16 current;
    s16 type;
    s32 passed;
    s32 next_entry;
    char *p;
    s32 price;

    current = dialog->cur;
    entries = dialog->entries;
    entry = &entries[current];
    if (entries == NULL) {
        return;
    }
    if (advance != 0) {
        dialog->prev = dialog->cur;
        dialog->time = game_frame_count[0];
        if (current != entry->next) {
            u16 f = entry->flags2;
            DialogEntry *n = &entries[entry->next];
            dialog->cur = entry->next;
            entry = n;
            dialog->sound = entry->flags2 & 1;
            if (f & 4) {
                dialog_state_short.owner = owner;
                dialog_state_short.menu = dialog;
                if (entry->flags & 0x4000) {
                    game_state_request(1, 1, 0, (s16)(entry->flags ^ 0x4000), 0);
                } else {
                    game_state_request(2, 1, (s16)entry->flags, 0, 0);
                }
            }
        }
    }
    if (dialog->cur == -1) {
        return;
    }
    dialog_current_text_id[0] = entry->text;
    type = entry->type;
    if (type == 6) {
        names = D_003D0FE0;
        libc_strcpy(0x70000000, text_get(entry->text));
        p = libc_strstr(0x70000000, dialog_price_placeholder);
        if (p != NULL) {
            p[1] = 's';
        }
        price = *(s32 *)(weapon_def_get(entry->arg, 0) + 0x64);
        libc_sprintf(num, dialog_price_format, price / 1000, names.s[language_setting[0] % 6], price % 1000);
        libc_sprintf(buf, 0x70000000, num);
    } else {
        libc_sprintf(buf, text_get(entry->text));
    }
    if (entry->type == 0) {
        return;
    }
    passed = entry_check(entry);
    next_entry = passed ? entry->yes : entry->no;
    if (next_entry == dialog->cur) {
        return;
    }
    dialog->cur = next_entry;
    dialog->time = game_frame_count[0];
    entry = &dialog->entries[next_entry];
    dialog->sound = entry->flags2 & 1;
    dialog_show_step(owner, dialog, 0);
}
