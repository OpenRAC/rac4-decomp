#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void *mp_message_queue_pop(void);
void *mp_message_free_list = 0;
void *mp_message_queue_head = 0;
void *mp_message_queue_tail = 0;

/* Removes the pending messages of the given type, and from the given sender unless the sender is
   -1, and relinks the rest. */
void mp_message_queue_remove(s32 type_index, s32 sender_id) {
    void *last_kept;
    void *first_kept;
    s32 done;
    void *record;

    last_kept = 0;
    first_kept = 0;
    done = 0;
    do {
        record = mp_message_queue_pop();
        if (record != 0) {
            if (*(s32 *)record != type_index || (sender_id != -1 && sender_id != *(s32 *)((u8 *)record + 8))) {
                mp_message_free_list = *(void **)((u8 *)mp_message_free_list + 0x19C);
                *(void **)((u8 *)record + 0x19C) = 0;
                if (last_kept != 0) {
                    *(void **)((u8 *)last_kept + 0x19C) = record;
                }
                last_kept = record;
                if (first_kept == 0) {
                    first_kept = last_kept;
                }
            }
        } else {
            done = 1;
        }
    } while (done == 0);
    mp_message_queue_head = first_kept;
    mp_message_queue_tail = last_kept;
}
