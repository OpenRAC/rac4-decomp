#include "common.h"
#include "names/game.h"

typedef struct ReadBuffer ReadBuffer;
struct ReadBuffer {
    char _p0[0x50000];
    s32 f50000;
    s32 f50004;
    s32 f50008;
};

/* Commits size bytes written to the read buffer, limited to the free space, and advances the
   write position with wrap. */
void read_buffer_end_put(ReadBuffer *buffer, s32 size) {
    s32 capacity;
    s32 count;
    s32 free_bytes;
    s32 added;

    count = buffer->f50004;
    capacity = buffer->f50008;
    free_bytes = capacity - count;
    added = (size < free_bytes) ? size : free_bytes;
    buffer->f50004 = (s32) (count + added);
    buffer->f50000 = (s32) ((s32) (buffer->f50000 + added) % capacity);
}
