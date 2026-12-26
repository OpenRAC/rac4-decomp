#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 kind;
    s32 f4;
    s32 id;
} ClientEvent;

typedef struct {
    s32 id;
    s32 info;
} Record;

typedef struct {
    u8 pad[0x1c];
    s32 count, total;
    u8 pad24[0x18];
    s32 recordCount;
    Record records[10];
    s32 ids[10];
    u8 padB8[0x170];
    s32 active[10];
    u8 enabled;
    u8 pad251[0x478];
    u8 index[0x130];
    u8 saved[10];
    char names[10][16];
    u8 types[10];
    u8 pad8ad[3];
    s32 values[10];
} State;
extern State online_session_state_pal;

typedef struct {
    char names[10][16];
    u8 slots[10][8], padF0[10];
    u8 types[10], ids[10], levels[10], flags[10], pad122[0x52];
    s32 values[10];
    u8 pad19C[10], count;
} Table;
/* Other profile routines expose this slot as either a pointer or a word. */
extern union {
    Table *ptr;
    s32 word;
} match_setup;
extern void net_send_match_rules(s32);
extern u8 net_retained_client_is_set(void);
extern s32 net_retained_client_get_id(void);
extern char *libc_strcpy(char *, const char *);
extern void net_request_game_report(void);

/* Callback for clients joining (kind 0) or leaving (kind 1) the game: keeps the active client
   list and, on leave, removes that client's players and records while remembering their names
   and types. */
void net_on_client_event(const ClientEvent *event) {
    Record kept_records[10];
    s32 do_remove, i, id, first_player, count;

    if (!event)
        return;
    if (event->kind == 0) {
        online_session_state_pal.active[online_session_state_pal.count] = event->id;
        online_session_state_pal.index[event->id] = online_session_state_pal.count;
        ++online_session_state_pal.count;
        if (online_session_state_pal.enabled)
            net_send_match_rules(event->id);
    }
    if (event->kind != 1)
        return;
    do_remove = 1;
    if (net_retained_client_is_set() && event->id == net_retained_client_get_id())
        do_remove = 0;

    if (match_setup.ptr && do_remove) {
        first_player = -1;
        for (i = 0; i < 10; ++i) {
            if (match_setup.ptr->ids[i] != event->id)
                continue;
            if (first_player == -1)
                first_player = i;
            if (match_setup.ptr->levels[0] >= 7 && !online_session_state_pal.saved[i]) {
                libc_strcpy(online_session_state_pal.names[i], match_setup.ptr->names[i]);
                online_session_state_pal.types[i] = match_setup.ptr->types[i];
                online_session_state_pal.values[i] = match_setup.ptr->values[i];
                online_session_state_pal.saved[i] = 1;
            }
            --match_setup.ptr->count;
            online_session_state_pal.total = match_setup.ptr->count;
            match_setup.ptr->names[i][0] = 0;
            if (i == 0 && online_session_state_pal.enabled && match_setup.ptr->levels[0] < 7)
                match_setup.ptr->levels[0] = 7;
            else if (i != 0)
                match_setup.ptr->levels[i] = 0;

            match_setup.ptr->ids[i] = 0xFF;
            match_setup.ptr->types[i] = 0xFF;
            match_setup.ptr->values[i] = -1;
            match_setup.ptr->slots[i][0] = 0;
            match_setup.ptr->flags[i] = 0;
        }

        if (first_player != -1) {
            s32 key = online_session_state_pal.ids[first_player];
            if (key != -1) {
                s32 kept = 0, k, j;
                for (k = 0; k < online_session_state_pal.recordCount; ++k) {
                    if (online_session_state_pal.records[k].id != key)
                        kept_records[kept++] = online_session_state_pal.records[k];
                }
                /* Address the first record directly for the copy back into the same table. */
                for (j = 0; j < kept; ++j)
                    (&online_session_state_pal.records[0])[j] = kept_records[j];
                online_session_state_pal.recordCount = kept;
                online_session_state_pal.ids[first_player] = -1;
            }
        }
        net_request_game_report();
    }

    if (do_remove) {
        s32 slot;
        for (slot = 0; slot < online_session_state_pal.count; ++slot) {
            if (online_session_state_pal.active[slot] == event->id) {
                count = online_session_state_pal.count;
                id = online_session_state_pal.active[count - 1];
                online_session_state_pal.active[slot] = id;
                online_session_state_pal.index[id] = slot;
                break;
            }
        }
        --online_session_state_pal.count;
    }
}
