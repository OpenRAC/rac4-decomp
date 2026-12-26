#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 id : 16;
    s32 value : 14;
    s32 rank : 2;
    s32 data;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
} Slot;

typedef struct {
    s16 f0;
    s16 head;
    s16 count;
    s16 f6;
    Slot slots[16];
} Ring;

extern Ring message_queue;
extern s32 D_00222110__pal[2];
extern s32 int_wrap_range(void *, s32, s32, s32);
extern s32 message_queue_find_insert_slot(s32 index, s16 rank);

/* Inserts a slot in the 16-slot ring: advances the head, shifts the slots from the head down to the place `message_queue_find_insert_slot` picks by rank, then fills that place. */
void message_queue_insert(s16 id, s16 value, s16 rank, s32 data, f32 x, f32 y, f32 z, f32 w)
{
    s32 i;
    s32 place;
    s32 prev;

    if (value <= -1) {
        value = -1;
    }
    message_queue.head = int_wrap_range(D_00222110__pal, message_queue.head + 1, 0, 0xF);
    message_queue.count++;
    place = message_queue_find_insert_slot(message_queue.head, rank);
    for (i = message_queue.head; i != place; i = prev) {
        prev = int_wrap_range(D_00222110__pal, i - 1, 0, 0xF);
        message_queue.slots[i].id = message_queue.slots[prev].id;
        message_queue.slots[i].value = message_queue.slots[prev].value;
        message_queue.slots[i].rank = message_queue.slots[prev].rank;
        message_queue.slots[i].data = message_queue.slots[prev].data;
        message_queue.slots[i].f8 = message_queue.slots[prev].f8;
        message_queue.slots[i].fC = message_queue.slots[prev].fC;
        message_queue.slots[i].f10 = message_queue.slots[prev].f10;
        message_queue.slots[i].f14 = message_queue.slots[prev].f14;
    }
    message_queue.slots[place].id = id;
    message_queue.slots[place].value = value;
    message_queue.slots[place].rank = rank;
    message_queue.slots[place].data = data;
    message_queue.slots[place].f8 = x;
    message_queue.slots[place].fC = y;
    message_queue.slots[place].f10 = z;
    message_queue.slots[place].f14 = w;
}
