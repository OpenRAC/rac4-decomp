/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct AlgSlotTable {
    char _p0[0x10];
    void **slots;
} AlgSlotTable;

struct MenuTransferTableEntry {
    void *f0;
    s32 f4;
    s32 f8;
    s32 fC;
    AlgSlotTable *f10;
};

extern u8 alg_pool_owner_type[];
extern u8 alg_named_key_handlers[];
extern s32 entry_list_append(void *, s32, s32);

/* Finds the first entry of the list (ended by a `alg_pool_owner_type` entry) whose words 0, 4 and 0xC equal
 * (kind, a, b); when the end entry has a slot for it, appends a `alg_named_key_handlers` pair for that entry to o. */
s32 alg_register_matching_item(void *o, void *kind, s32 a, s32 b, const MenuTransferTableEntry *const *list)
{
    s32 found = -1;
    s32 i = 0;
    s32 last;

    do {
        last = i;
        if (list[i] == NULL) {
            return 0;
        }
        if (found == -1 && list[i]->f0 == kind && list[i]->f4 == a && list[i]->fC == b) {
            found = i;
        }
    } while (list[i++]->f0 != alg_pool_owner_type);

    if (found == -1) {
        return 0;
    }
    if (list[last]->f10->slots[found] == NULL) {
        return 0;
    }
    return entry_list_append(o, (s32)alg_named_key_handlers, (s32)list[found]->f10->slots + 0x14);
}
