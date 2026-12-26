#include "common.h"
#include "names/levels.h"

extern s32 mp_message_node_alloc(void);
extern void mp_message_queue_append(s32 arg0);
extern s32 mp_message_queue_pop(void);
extern void *mp_message_type_get(u32 arg0);
extern void func_007099C8(s32 arg0);
extern void func_00709A20(void);

typedef struct {
    s32 w[0x67];
    s32 next;
} MessageEntry;

/* Calls the handler of the message type and, when it returns 0 or 1, copies the record into a
   free slot of the matching list, making room first if none is free. */
void mp_message_dispatch(s32 *record) {
    void *e;
    s32 r;

    e = mp_message_type_get(*record);
    if (e != 0) {
        r = (*(s32 (**)(s32, s32 *, s32))((u8 *)e + 8))(0, record, *(s32 *)((u8 *)e + 0xC));
        if (r == 0) {
            MessageEntry *a = (MessageEntry *)mp_message_node_alloc();
            if (a == 0) {
                mp_message_queue_pop();
                a = (MessageEntry *)mp_message_node_alloc();
            }
            if (a != 0) {
                *a = *(MessageEntry *)record;
                a->next = 0;
            }
            mp_message_queue_append((s32)a);
        } else if (r == 1) {
            MessageEntry *b = (MessageEntry *)mp_message_node_alloc();
            if (b == 0) {
                func_00709A20();
                b = (MessageEntry *)mp_message_node_alloc();
            }
            if (b != 0) {
                *b = *(MessageEntry *)record;
                b->next = 0;
            }
            func_007099C8((s32)b);
        }
    }
}
