#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 owner_key;
    f32 weapon_shares[0x14];
} KillCreditRecord;

extern void fill_words(void *, s32, s32);
extern KillCreditRecord kill_credit_records_short[];

static inline s32 find_or_alloc(s32 key) {
    s32 empty;
    s32 i;
    KillCreditRecord *entry;

    empty = -1;
    for (i = 0; i < 3; i++) {
        if (kill_credit_records_short[i].owner_key == key) {
            return i;
        }
        if (kill_credit_records_short[i].owner_key == 0) {
            empty = i;
        }
    }
    if (empty >= 0) {
        entry = &kill_credit_records_short[empty];
        fill_words(entry, 0, sizeof(KillCreditRecord));
        entry->owner_key = key;
        return empty;
    }
    return -1;
}

/* Adds farg to weapon arg1's share in the credit record of key arg0, reusing record arg2 or
   allocating one of three. Returns the record index, or -1 when full. */
s32 kill_credit_add(s32 key, s32 weapon, f32 amount, s32 record) {
    s32 slot;

    if (weapon < 0 || weapon >= 0x14) {
        return record;
    }
    slot = -1;
    if (record != -1 && kill_credit_records_short[record].owner_key == key) {
        slot = record;
    } else {
        slot = find_or_alloc(key);
        if (slot == -1) {
            return -1;
        }
    }
    kill_credit_records_short[slot].weapon_shares[weapon] += amount;
    return slot;
}
