#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 kind;
    s32 f4;
    s32 id;
} Event;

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
extern State D_001721E0;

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
extern void func_00160A70(s32);
extern u8 func_0015C770(void);
extern s32 func_0015C748(void);
extern char *libc_strcpy(char *, const char *);
extern void func_0015B960(void);

/* Callback for clients joining (kind 0) or leaving (kind 1) the game: keeps the active client
   list and, on leave, removes that client's players and records while remembering their names
   and types. */
void func_0015C2E8(const Event *event) {
    Record kept_records[10];
    s32 do_remove, i, id, first_player, count;

    if (!event)
        return;
    if (event->kind == 0) {
        D_001721E0.active[D_001721E0.count] = event->id;
        D_001721E0.index[event->id] = D_001721E0.count;
        ++D_001721E0.count;
        if (D_001721E0.enabled)
            func_00160A70(event->id);
    }
    if (event->kind != 1)
        return;
    do_remove = 1;
    if (func_0015C770() && event->id == func_0015C748())
        do_remove = 0;

    if (match_setup.ptr && do_remove) {
        first_player = -1;
        for (i = 0; i < 10; ++i) {
            if (match_setup.ptr->ids[i] != event->id)
                continue;
            if (first_player == -1)
                first_player = i;
            if (match_setup.ptr->levels[0] >= 7 && !D_001721E0.saved[i]) {
                libc_strcpy(D_001721E0.names[i], match_setup.ptr->names[i]);
                D_001721E0.types[i] = match_setup.ptr->types[i];
                D_001721E0.values[i] = match_setup.ptr->values[i];
                D_001721E0.saved[i] = 1;
            }
            --match_setup.ptr->count;
            D_001721E0.total = match_setup.ptr->count;
            match_setup.ptr->names[i][0] = 0;
            if (i == 0 && D_001721E0.enabled && match_setup.ptr->levels[0] < 7)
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
            s32 key = D_001721E0.ids[first_player];
            if (key != -1) {
                s32 kept = 0, k, j;
                for (k = 0; k < D_001721E0.recordCount; ++k) {
                    if (D_001721E0.records[k].id != key)
                        kept_records[kept++] = D_001721E0.records[k];
                }
                /* Address the first record directly for the copy back into the same table. */
                for (j = 0; j < kept; ++j)
                    (&D_001721E0.records[0])[j] = kept_records[j];
                D_001721E0.recordCount = kept;
                D_001721E0.ids[first_player] = -1;
            }
        }
        func_0015B960();
    }

    if (do_remove) {
        s32 slot;
        for (slot = 0; slot < D_001721E0.count; ++slot) {
            if (D_001721E0.active[slot] == event->id) {
                count = D_001721E0.count;
                id = D_001721E0.active[count - 1];
                D_001721E0.active[slot] = id;
                D_001721E0.index[id] = slot;
                break;
            }
        }
        --D_001721E0.count;
    }
}
