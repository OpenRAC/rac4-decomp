/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    u32 key;
    s32 size;
    u8 data[0x1F8];
} Slot_1ED3F48;

typedef struct {
    s32 f0;
    u32 last;
    s32 count;
    Slot_1ED3F48 slot[64];
} Table_1ED3F48;

extern void libc_memcpy(void *, void *, s32);

/* Stores a packet of up to 0x1F8 bytes in the slot its sequence number picks, dropping a stale
   entry there first and remembering the newest marked number. */
void func_01ED3F48(Table_1ED3F48 *table, u32 key, void *data, u32 size) {
    Slot_1ED3F48 *slot;
    u32 part = key & 0x3F;
    u32 number = key & 0x1FFFFFFF;

    if (table == 0) {
        return;
    }
    slot = &table->slot[part];
    if (slot->size != 0) {
        part = slot->key & 0x3F;
        part = (part - number) & 0x1FFFFFFF;
        if (part - 1 <= 0x0FFFFFFD) {
            return;
        }
        slot->size = 0;
        table->count--;
    }
    if (key & 0x40000000) {
        part = table->last & 0x1FFFFFFF;
        part = (number - part) & 0x40;
        if (part != 0) {
            table->last = key;
        }
    }
    slot->key = key;
    if (size != 0) {
        if (size < 0x1F9) {
            libc_memcpy(slot->data, data, size);
            slot->size = size;
            table->count++;
        }
    }
}
