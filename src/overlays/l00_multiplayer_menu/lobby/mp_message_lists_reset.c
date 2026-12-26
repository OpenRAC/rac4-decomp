#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { u8 pad[0x19C]; void *next; } MessageEntry;
extern MessageEntry mp_message_node_pool[];
u8 mp_chat_log_wrapped = 0;
s32 mp_chat_log_next = 0;
void *mp_message_free_list = 0;
s32 mp_message_queue_head = 0;
s32 mp_message_queue_tail = 0;
s32 mp_message_deferred_head = 0;
s32 mp_message_deferred_tail = 0;
/* Initialise a free list of 128 entries. */
void mp_message_lists_reset(void) {
    s32 i;
    mp_chat_log_wrapped = 0;
    mp_chat_log_next = 0;
    for (i = 127; i >= 0; i--) mp_message_node_pool[i].next = &mp_message_node_pool[i + 1];
    mp_message_free_list = mp_message_node_pool;
    mp_message_node_pool[127].next = 0;
    mp_message_queue_head = 0;
    mp_message_queue_tail = 0;
    mp_message_deferred_head = 0;
    mp_message_deferred_tail = 0;
}
