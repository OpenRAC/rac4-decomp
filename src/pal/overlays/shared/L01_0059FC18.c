#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00;
    u8 active;
    u8 pad02[0x3E];
    vu0_q vectors[3];
    f32 scale;
    u8 pad74[4];
    void *owner;
} Entry;

extern void func_0046C7D0(void *owner, void *entry);

/* Unlink an active entry from its owner and reset its vectors. */
void func_L01_0059FC18(void *owner, Entry *entry)
{
    void *current = entry->owner;

    if (current && current == owner && entry->active) {
        func_0046C7D0(current, entry);
    }
    do {
        entry->active = 0;
        entry->scale = 1.0f;
    } while (0);
    qzero(&entry->vectors[2]);
    qzero(&entry->vectors[1]);
    qzero(&entry->vectors[0]);
}
