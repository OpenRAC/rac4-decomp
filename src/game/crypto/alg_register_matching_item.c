/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* PAL donor: src/pal/game/crypto/alg_register_matching_item.c at 4df24763. */

typedef struct AlgSlotTable {
    char _p0[0x10];
    void **slots;
} AlgSlotTable;

typedef struct MenuTransferTableEntry MenuTransferTableEntry;

struct MenuTransferTableEntry {
    void *kind;
    s32 operation;
    s32 f8;
    s32 identifier;
    AlgSlotTable *slot_table;
};

extern u8 alg_pool_owner_type[];
extern u8 alg_named_key_handlers[];
extern s32 entry_list_append(void *, s32, s32);

/* Finds the first entry of the list (ended by a `alg_pool_owner_type` entry) whose words 0, 4 and 0xC equal
 * (kind, a, identifier); when the end entry has a slot for it, appends a `alg_named_key_handlers` pair for that entry to context. */
s32 alg_register_matching_item(void *context, void *kind, s32 operation, s32 identifier, const MenuTransferTableEntry *const *list) {
    s32 found = -1;
    s32 i = 0;
    s32 last;

    do {
        last = i;
        if (list[i] == NULL) {
            return 0;
        }
        if (found == -1 && list[i]->kind == kind && list[i]->operation == operation && list[i]->identifier == identifier) {
            found = i;
        }
    } while (list[i++]->kind != alg_pool_owner_type);

    if (found == -1) {
        return 0;
    }
    if (list[last]->slot_table->slots[found] == NULL) {
        return 0;
    }
    return entry_list_append(context, (s32)alg_named_key_handlers, (s32)list[found]->slot_table->slots + 0x14);
}
