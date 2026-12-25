#include "common.h"
#include "names/game.h"

char D_00222123 = 0;

/* Looks up the handler registered for a type id in a 8-slot hashed table of no-argument
   operations. Returns 0 at an empty slot or when none matches; slots holding the deleted marker
   are skipped. */
void *gui_handlers_find_void(void *table, u32 type_id)
{
    u8 *keys = (u8 *)table + 8;
    s32 i;
    u32 slot;
    void *deleted;
    table = (u8 *)table + 12;
    i = 0;
    deleted = &D_00222123;
    slot = type_id & 7;
    for (; i < 8; i++) {
        u32 offset = (slot & 7) << 3;
        void *value = *(void **)((u8 *)table + offset);
        if (value == NULL) {
            return NULL;
        }
        if (*(u32 *)(keys + offset) == type_id && value != deleted) {
            return value;
        }
        slot += 0x13D573;
    }
    return NULL;
}
