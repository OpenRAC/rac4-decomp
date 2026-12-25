/* cflags: @ee296 @eeas -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"

#include "network_slot_queue.h"
#include "names/pal/resident_data.h"

extern const u8 libc_ctype_table[];
extern u32 D_0016E580;
extern u32 D_0016E584;
extern s32 func_01EF7CA8(void *, u32);

static inline s32 first_folded_char(NetworkSlotQueue *queue)
{
    s32 c = (s8)*func_01EF7C5C__pal(queue);
    return (libc_ctype_table[c] & 1) != 0 ? c + 0x20 : c;
}

/* Step between groups of entries with the same initial character. */
void func_01EF7B14__pal(void *arg, u32 direction)
{
    NetworkSlotQueue *queue = arg;
    s32 origin;
    s8 initial;
    s32 first = (s8)*func_01EF7C5C__pal(queue);

    origin = queue->current;
    if (libc_ctype_table[first] & 1)
        first += 0x20;
    initial = first;
    goto advance;
again:
    if (initial != first_folded_char(queue)) {
        if (direction == D_0016E584) {
            s8 previous = first_folded_char(queue);
            do {
                func_01EF7CA8(queue, D_0016E584);
            } while (previous == first_folded_char(queue));
            func_01EF7CA8(queue, D_0016E580);
        }
        return;
    }
advance:
    func_01EF7CA8(queue, direction);
    if (queue->current != origin)
        goto again;
    func_01EF7CA8(queue, direction);
}
