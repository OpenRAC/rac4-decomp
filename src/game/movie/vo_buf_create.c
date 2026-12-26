#include "common.h"
#include "names/game.h"

/* One decoded picture: a tag (0 is empty), its number and the picture itself. */
typedef struct {
    s32 ready;
    s32 index;
    u8 picture[0x27E38];
} Slot;

/* The queue of decoded pictures. next and filled change in the interrupt that shows a picture, and `vo_buf_inc_count` turns
 * interrupts off to change them, so they are volatile there and here. */
typedef struct {
    s32 frames;
    Slot *slots;
    volatile s32 next; /* volatile: the interrupt that shows a picture */
    volatile s32 filled; /* volatile: the interrupt that shows a picture */
    s32 count;
} Queue;

/* Sets up the queue over count pictures, with every one empty and numbered. */
void vo_buf_create(Queue *queue, s32 frames, Slot *slots, s32 count) {
    s32 i;

    queue->filled = 0;
    queue->frames = frames;
    queue->slots = slots;
    queue->count = count;
    queue->next = 0;
    for (i = 0; i < count; i++) {
        queue->slots[i].ready = 0;
        queue->slots[i].index = i;
    }
}
