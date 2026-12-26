/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    u32 key;
    s32 size;
    u8 data[0x1F8];
} FragmentSlot;

typedef struct {
    s32 read_sequence;
    u32 last;
    s32 count;
    FragmentSlot slot[64];
} FragmentRing;

extern void libc_memcpy(void *, void *, s32);

/* Stores a packet of up to 0x1F8 bytes in the slot its sequence number picks, dropping a stale
   entry there first and remembering the newest marked number. */
void media_fragment_ring_write(FragmentRing *table, u32 key, void *data, u32 size) {
    FragmentSlot *slot;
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
