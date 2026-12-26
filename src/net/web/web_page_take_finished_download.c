/* cflags: @ee296 -Os -G0 -mno-split-addresses @eeas */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    s32 w[0x264 / 4];
    s32 f264;
} WebDownloadRecord;
typedef struct {
    WebDownloadRecord slots[2];
    s32 count;
    s8 used[2];
} Queue;
typedef struct {
    u8 pad[0x3538];
    Queue queue;
} Owner;

extern void *libc_memset(void *, s32, u32);

/* Hands out the first queued message, keeping the caller's own last word, and frees its slot. */
void web_page_take_finished_download(Owner *owner, WebDownloadRecord *out)
{
    Queue *q = &owner->queue;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (q->used[i]) {
            s32 keep[2]; /* two words, as the frame shows; the second is not used */
            s32 *count;

            keep[0] = out->f264;
            *out = q->slots[i];
            out->f264 = keep[0];
            libc_memset(&q->slots[i], 0, sizeof(WebDownloadRecord));
            q->used[i] = 0;
            count = &q->count;
            (*count)--;
            return;
        }
    }
}
