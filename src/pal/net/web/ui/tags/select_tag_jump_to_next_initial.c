/* cflags: @ee296 @eeas -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"

#include "network_slot_queue.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern const u8 libc_ctype_table[];
extern u32 select_tag_next_step;
extern u32 select_tag_previous_step;
extern s32 select_tag_step_selection(void *, u32);

static inline s32 first_folded_char(NetworkSlotQueue *queue)
{
    s32 c = (s8)*select_tag_get_current_text(queue);
    return (libc_ctype_table[c] & 1) != 0 ? c + 0x20 : c;
}

/* Step between groups of entries with the same initial character. */
void select_tag_jump_to_next_initial(void *arg, u32 direction)
{
    NetworkSlotQueue *queue = arg;
    s32 origin;
    s8 initial;
    s32 first = (s8)*select_tag_get_current_text(queue);

    origin = queue->current;
    if (libc_ctype_table[first] & 1)
        first += 0x20;
    initial = first;
    goto advance;
again:
    if (initial != first_folded_char(queue)) {
        if (direction == select_tag_previous_step) {
            s8 previous = first_folded_char(queue);
            do {
                select_tag_step_selection(queue, select_tag_previous_step);
            } while (previous == first_folded_char(queue));
            select_tag_step_selection(queue, select_tag_next_step);
        }
        return;
    }
advance:
    select_tag_step_selection(queue, direction);
    if (queue->current != origin)
        goto again;
    select_tag_step_selection(queue, direction);
}
