/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 prefix[0x16];
    u8 sequence;
    u8 data[0x81];
} Packet;

typedef struct Entry Entry;
struct Entry {
    Packet packet;
    Entry *prev;
    Entry *next;
    u8 used;
};

typedef struct {
    u8 pad[0x58];
    Entry entries[16];
    u8 a98;
    u8 a99;
    s32 sequence;
    s32 count;
    s32 time;
    u8 aa8;
    s8 delay;
    u8 streak;
    Entry *current;
    Entry *head;
} Queue;

extern s32 game_frame_count[1];

static inline void startPacket(Queue *q, Entry *entry)
{
    q->current = entry;
    q->a98 = 0;
    q->a99 = 0;
    q->sequence = q->current->packet.sequence;
    if (game_frame_count[0] - q->time < 600)
        q->streak++;
    else
        q->streak = 0;
    if (q->streak > 10 && q->delay > 4)
        q->delay = 4;
    q->time = game_frame_count[0];
}

/* Puts a received voice packet into the 16-entry playback queue in sequence order, allowing for
   the byte counter wrapping and dropping old or duplicate packets; restarts playback from the
   newest packet when nothing is playing. */
void voice_queue_insert(Queue *queue, Packet *packet)
{
    s32 sequence = packet->sequence;
    s32 last_sequence = queue->sequence;
    s32 age;
    s32 wrapped;
    Entry *prev;
    Entry *next;
    Entry *entry;
    s32 i;

    if (last_sequence >= sequence)
        age = last_sequence - sequence;
    else {
        s32 wrapped = sequence - 256;
        age = last_sequence - wrapped;
    }
    if (age < 100)
        return;
    if (game_frame_count[0] - queue->time > 600)
        queue->streak = 0;
    if (queue->count == 0) {
        queue->head = &queue->entries[0];
        queue->head->next = NULL;
        queue->head->prev = NULL;
        queue->head->packet = *packet;
        queue->head->used = 1;
        queue->count++;
        if (queue->time)
            startPacket(queue, queue->head);
        else
            queue->delay = 2;
        return;
    }
    if (queue->count == 16) {
        s32 last = queue->head->packet.sequence;
        if (sequence < last && last - sequence < 100)
            return;
        if (last < sequence) {
            s32 wrapped = sequence - 256;
            if (last - wrapped < 100)
                return;
        }
        queue->head->packet = *packet;
        return;
    }
    prev = NULL;
    wrapped = sequence - 256;
    for (next = queue->head; next; next = next->next) {
        s32 current = next->packet.sequence;
        if (current == sequence)
            return;
        if (!((sequence < current && current - sequence < 100) || (current < sequence && current - wrapped < 100)))
            break;
        if (next == queue->current)
            break;
        prev = next;
    }
    for (i = 0; i < 16; i++) {
        if (!queue->entries[i].used) {
            entry = &queue->entries[i];
            entry->used = 1;
            entry->prev = prev;
            entry->packet = *packet;
            if (!prev) {
                entry->next = queue->head;
                queue->head->prev = entry;
                queue->head = entry;
            } else {
                entry->next = next;
                prev->next = entry;
                if (next)
                    next->prev = entry;
            }
            break;
        }
    }
    queue->count++;
    if (!queue->current) {
        next = queue->head;
        while (next->next)
            next = next->next;
        startPacket(queue, next);
    }
}
