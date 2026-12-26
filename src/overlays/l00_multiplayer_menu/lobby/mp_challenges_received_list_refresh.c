#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_session;
extern char *libc_strcpy(char *, char *);
extern s32 libc_strlen(u8 *);
extern void func_005C17B0(void *, void *, s32);
extern s32 mp_clan_request_challenges(void *, u8, s32);
extern s32 mp_clan_find_by_id(void *, s32, s32);

typedef struct {
    u8 pad0[0x1C];
    s32 challenger_id;
    s32 challenged_id;
    u8 pad24[0x19C];
    s32 challenge_id;
} ClanChallenge;

typedef struct {
    s32 f0;
    s32 entry_count;
    ClanChallenge **entries;
} ChallengeList;

typedef struct {
    s32 local_player_id;
    u8 pad4[0x4F4];
    u8 f4F8;
    u8 pad4F9[3];
    s32 current_list;
    u8 is_busy;
    u8 pad501[7];
    s32 revision;
    u8 pad50C[4];
    ChallengeList lists[1];
} ClanData;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x50];
    s32 *vtable;
} ListWidget;

typedef struct {
    u8 pad0[0xBC];
    ListWidget *fBC;
    u8 padC0[0x1A5];
    u8 sent_loading;
    u8 pad266[0x146];
    s32 received_revision;
    u8 received_dirty;
    u8 received_loading;
    u8 pad3B2[2];
    s32 received_count;
    s32 received_ids[16];
    char received_names[16][16];
    u8 pad4F8[5];
    u8 f4FD;
} ChallengesScreen;

/* Refreshes the second list on the challenges screen in the same way, taking entries whose field
   +0x20 is the local player and showing the name from field +0x1C. */
void mp_challenges_received_list_refresh(ChallengesScreen *screen) {
    char *sp[16];
    char buf[16][0x50];
    ClanData *data;
    ChallengeList *entries;
    ClanChallenge *entry;
    s32 i;
    s32 entry_count;
    s32 selected_id;
    s32 selected_row;
    s32 j;
    s32 r;

    data = *(ClanData **)(mp_session + 0x3C);
    if (screen->received_dirty == 1) {
        if (data->is_busy != 0) {
            return;
        }
        if (screen->sent_loading == 0 && screen->received_loading == 0 && screen->f4FD == 0) {
            mp_clan_request_challenges(data, 0, 0);
            screen->received_loading = 1;
            screen->received_revision = data->revision;
            screen->received_dirty = 0;
        }
    }
    if (data->is_busy != 0 || screen->received_loading == 0) {
        return;
    }
    if (data->revision == screen->received_revision) {
        return;
    }
    entries = 0;
    if (data->f4F8 != 0 && data->current_list >= 0) {
        entries = &data->lists[data->current_list];
    }
    screen->received_loading = 0;
    if (entries == 0) {
        return;
    }
    if (data->revision == screen->received_revision) {
        return;
    }
    selected_id = -1;
    screen->received_revision = data->revision;
    entry_count = entries->entry_count;
    screen->received_count = 0;
    selected_row = 0;
    r = ((s32 (*)(ListWidget *))screen->fBC->vtable[0xA8 / 4])(screen->fBC);
    if (r != selected_id) {
        selected_id = screen->received_ids[r];
    }
    for (i = 0; i < entry_count && screen->received_count < 16; i++) {
        entry = entries->entries[i];
        if (entry->challenged_id == data->local_player_id) {
            s32 n;

            screen->received_ids[screen->received_count] = entry->challenge_id;
            r = mp_clan_find_by_id(data, entry->challenger_id, entry->challenger_id);
            libc_strcpy(screen->received_names[screen->received_count], (char *)(r + 0x20));
            n = screen->received_count;
            sp[n] = screen->received_names[n];
            if ((selected_id ^ screen->received_ids[n]) == 0) {
                selected_row = n;
            }
            screen->received_count = n + 1;
        }
    }
    for (j = 0; j < screen->received_count; j++) {
        func_005C17B0(buf[j], sp[j], libc_strlen((u8 *)sp[j]));
        sp[j] = buf[j];
    }
    ((void (*)(ListWidget *, s32, char **))screen->fBC->vtable[0x80 / 4])(screen->fBC, screen->received_count, sp);
    ((void (*)(ListWidget *, s32))screen->fBC->vtable[0xA4 / 4])(screen->fBC, selected_row);
    if (screen->received_count > 0) {
        if (screen->fBC->f4 < 4) {
            ((void (*)(ListWidget *, s32, s32))screen->fBC->vtable[0x20 / 4])(screen->fBC, 4, 0);
        }
    } else if (screen->fBC->f4 >= 4) {
        ((void (*)(ListWidget *, s32, s32))screen->fBC->vtable[0x20 / 4])(screen->fBC, 3, 0);
    }
}
