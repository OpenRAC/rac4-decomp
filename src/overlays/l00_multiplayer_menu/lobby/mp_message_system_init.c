#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 type_id;
    s8 channel_enabled[2];
    u8 pad[2];
    s32 f8;
    s32 fC;
} MessageType;

typedef struct {
    u8 pad[0x19C];
    void *next;
} MessageNode;

extern s32 mp_message_type_register(s32, s32, s32);
extern void mp_message_receive(void *);
extern void func_L00_007093B8(void *);
extern void func_L00_007094D8(void *);
extern s32 mp_chat_log_append_wrapped(s32, void *, s32);

extern s32 mp_session;
extern MessageType mp_message_types[];
extern MessageNode mp_message_node_pool[];
extern char mp_unread_message_label_saved_text[];

u8 mp_message_types_initialized = 0;
u8 mp_message_queue_busy = 0;
s32 mp_message_type_count = 0;
s32 D_00220A08 = 0;
void *mp_message_free_list = 0;
s32 mp_message_queue_head = 0;
s32 mp_message_queue_tail = 0;
s32 mp_message_deferred_head = 0;
s32 mp_message_deferred_tail = 0;
s32 mp_unread_blink_frame = 0;
void *mp_unread_message_icon = 0;
void *mp_unread_message_label = 0;
u8 mp_chat_log_wrapped = 0;
s32 mp_chat_log_next = 0;

/* Initialize the handler table and record free list, then install the message callbacks. */
void mp_message_system_init(void)
{
    s32 i;
    s32 j;
    s32 slot;

    mp_message_types_initialized = 1;
    for (i = 0; i < 57; i++) {
        mp_message_types[i].type_id = i;
        for (j = 1; j >= 0; j--) {
            mp_message_types[i].channel_enabled[j] = 0;
        }
    }

    mp_message_type_count = 0;
    D_00220A08 = mp_message_type_register((s32)mp_chat_log_append_wrapped, 0, 1);

    for (slot = 127; slot >= 0; slot--) {
        mp_message_node_pool[slot].next = &mp_message_node_pool[slot + 1];
    }
    mp_message_node_pool[127].next = 0;
    mp_message_free_list = mp_message_node_pool;
    mp_unread_message_label_saved_text[0] = 0;
    mp_message_queue_head = 0;
    mp_message_queue_tail = 0;
    mp_message_deferred_head = 0;
    mp_message_deferred_tail = 0;
    mp_unread_blink_frame = 0;
    mp_unread_message_icon = 0;
    mp_unread_message_label = 0;
    mp_chat_log_wrapped = 0;
    mp_chat_log_next = 0;
    mp_message_queue_busy = 0;
    *(s32 *)((u8 *)mp_session + 0x24) = (s32)((u8 *)mp_message_receive);
    *(s32 *)((u8 *)mp_session + 0x20) = (s32)func_L00_007094D8;
}
