/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct {
    u8 pad000[0x264];
    void *f264;
} Message;

typedef struct {
    Message items[2];
    s32 count;
    s8 used[4];
} Queue;

typedef struct {
    u8 pad0000[0x3538];
    Queue queue;
} Session;

extern void libc_memset(void *, s32, s32);

/* Copies a message; the target keeps its own method table. */
static __inline__ void assign(Message *to, const Message *from) {
    struct { void *p; void *q; } saved;

    saved.p = to->f264;
    *to = *from;
    to->f264 = saved.p;
}

/* Takes the first message that waits in the queue. */
static __inline__ void take_message(Queue *queue, Message *message) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (queue->used[i]) {
            s32 *count;

            assign(message, &queue->items[i]);
            libc_memset(&queue->items[i], 0, sizeof(Message));
            queue->used[i] = 0;
            count = &queue->count;
            (*count)--;
            break;
        }
    }
}

/* Takes the first message that waits in the session's queue, as `web_page_handle_response` does. */
void web_page_take_finished_download(Session *session, Message *message) {
    take_message(&session->queue, message);
}
