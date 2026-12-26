#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* stores its arguments in two globals, clears two words, and calls `dcache_sync_range` on two buffers */
extern void dcache_sync_range(void *, void *);

void *snd_reply_buffer = 0;
s32 snd_reply_count = 0;

/* Records a reply buffer of 'count' words and zeroes its first and last marker words, writing
   them back from the data cache so the sound processor's reply can be detected. */
void snd_prepare_reply_buffer(u8 *buffer, s32 count) {
    s32 byte_offset;
    u8 *last;

    byte_offset = count * 4;
    snd_reply_count = count;
    snd_reply_buffer = buffer;
    *(s32 *)((u32)byte_offset + (u32)buffer + 4) = 0;
    *(s32 *)buffer = 0;
    dcache_sync_range(buffer, buffer + 3);
    byte_offset += 4;
    last = buffer + byte_offset;
    dcache_sync_range(last, last + 3);
}
