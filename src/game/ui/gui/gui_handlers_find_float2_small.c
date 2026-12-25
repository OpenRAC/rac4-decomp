#include "common.h"
#include "names/game.h"

char D_00222114 = 0;

/* Looks up the handler registered for a type id in a 3-slot hashed table of two-float setters.
   Returns 0 at an empty slot or when none matches; slots holding the deleted marker are skipped. */
void *gui_handlers_find_float2_small(void *table, u32 type_id)
{
    u8 *keys = (u8 *)table + 8;
    s32 i;
    u32 step;
    u32 size;
    void *deleted;
    table = (u8 *)table + 12;
    i = 0;
    size = 3;
    deleted = &D_00222114;
    step = 0;
    for (; i < 3; i++) {
        u32 offset = ((step + type_id % size) % size) << 3;
        void *value = *(void **)((u8 *)table + offset);
        if (value == NULL) {
            return NULL;
        }
        if (*(u32 *)(keys + offset) == type_id && value != deleted) {
            return value;
        }
        step += 0x13D573;
    }
    return NULL;
}
