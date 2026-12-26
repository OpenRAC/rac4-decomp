#include "common.h"
#include "names/pal/game.h"

typedef struct AudioDecoder {
    s32 state, type;
    char pad[0x28];
    s32 header_bytes;
    char *ring_data;
    s32 write_position, buffered_bytes, capacity;
} AudioDecoder;

/* Return one or two contiguous ranges from the buffered data. */
void audio_decoder_begin_put(AudioDecoder *p, void **first, s32 *firstSize, void **second, s32 *secondSize)
{
    if (!p->state) {
        if (p->type != 4) {
            *first = (char *)p + (p->header_bytes + 8);
            *firstSize = 0x28 - p->header_bytes;
            *second = p->ring_data;
            *secondSize = p->capacity;
        } else {
            *first = p->ring_data;
            *firstSize = p->capacity;
            *second = 0;
            *secondSize = 0;
        }
    } else {
        s32 size = p->capacity - p->buffered_bytes;
        s32 offset = p->write_position;
        if (p->capacity - offset >= size) {
            *first = p->ring_data + offset;
            *firstSize = size;
            *second = 0;
            *secondSize = 0;
        } else {
            *first = p->ring_data + offset;
            *firstSize = p->capacity - p->write_position;
            *second = p->ring_data;
            *secondSize = size - (p->capacity - p->write_position);
        }
    }
}
