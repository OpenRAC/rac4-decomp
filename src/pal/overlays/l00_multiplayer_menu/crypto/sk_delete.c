/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    s32 count;
    void **entries;
} List;

/* Removes the entry at index from the stack, closes the gap and returns the removed pointer, or
   0 if the index is out of range. */
void *sk_delete(List *stack, s32 index)
{
    void *entry;
    s32 last;
    s32 i;

    if (!stack->count || index < 0 || index >= stack->count)
        return 0;
    entry = stack->entries[index];
    last = stack->count - 1;
    if (index != last) {
        for (i = index; i < last; i++) {
            stack->entries[i] = stack->entries[i + 1];
        }
    }
    stack->count--;
    return entry;
}
