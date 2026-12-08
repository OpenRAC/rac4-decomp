/* cflags: -G0 -mno-split-addresses */
/*
 * PAL near match. BYTES 161/328 (64 words differ).
 *
 * The character tests and likely branches differ, as do the register saves and queue-step placement.
 * The draft uses the shared NetworkSlotQueue ABI. Reconcile the private 01EF7CA8 view and verify the biased character-table domain before accepting signed byte indices outside ASCII.
 * 5/15 checked references match at their offsets. 10/10 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EF7B14 nonmatching/pal/net/func_01EF7B14.c --diff
 */
#include "common.h"

#include "network_slot_queue.h"

extern const u8 D_00191F81[];
extern s32 D_0016E600__pal;
extern s32 D_0016E604__pal;
extern s32 func_01EF7CA8(NetworkSlotQueue *, u32);

static inline s32 first_folded_char(NetworkSlotQueue *queue)
{
    s32 c = (s8)*func_01EF7C5C(queue);
    return (D_00191F81[c] & 1) != 0 ? c + 0x20 : c;
}

/* Step between groups of entries with the same initial character. */
void func_01EF7B14(NetworkSlotQueue *queue, s32 direction)
{
    s32 origin;
    s8 initial;
    s32 first = (s8)*func_01EF7C5C(queue);
    origin = queue->current;
    if (D_00191F81[first] & 1)
        first += 0x20;
    initial = first;
    goto advance;
again:
    if (initial != first_folded_char(queue))
        goto changed;
advance:
    func_01EF7CA8(queue, direction);
    if (queue->current != origin)
        goto again;
    func_01EF7CA8(queue, direction);
    return;
changed:

    if (direction == D_0016E604__pal) {
        s8 previous = first_folded_char(queue);
        do {
            func_01EF7CA8(queue, D_0016E604__pal);
        } while (previous == first_folded_char(queue));
        func_01EF7CA8(queue, D_0016E600__pal);
    }
}
