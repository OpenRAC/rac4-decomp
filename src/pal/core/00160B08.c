/* cflags: -mno-split-addresses */
#include "common.h"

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

extern s32 D_0021DE40[1];

static inline void startPacket(Queue *q, Entry *entry)
{
    q->current = entry;
    q->a98 = 0;
    q->a99 = 0;
    q->sequence = q->current->packet.sequence;
    if (D_0021DE40[0] - q->time < 600)
        q->streak++;
    else
        q->streak = 0;
    if (q->streak > 10 && q->delay > 4)
        q->delay = 4;
    q->time = D_0021DE40[0];
}

/* Insert an incoming packet in sequence order across the byte counter wrap. */
void func_00160B08(Queue *q, Packet *packet)
{
    s32 seq = packet->sequence;
    s32 prior = q->sequence;
    s32 difference;
    s32 wrapped;
    Entry *prev;
    Entry *next;
    Entry *entry;
    s32 i;

    if (prior >= seq)
        difference = prior - seq;
    else {
        s32 wrapped = seq - 256;
        difference = prior - wrapped;
    }
    if (difference < 100)
        return;
    if (D_0021DE40[0] - q->time > 600)
        q->streak = 0;
    if (q->count == 0) {
        q->head = &q->entries[0];
        q->head->next = NULL;
        q->head->prev = NULL;
        q->head->packet = *packet;
        q->head->used = 1;
        q->count++;
        if (q->time)
            startPacket(q, q->head);
        else
            q->delay = 2;
        return;
    }
    if (q->count == 16) {
        s32 last = q->head->packet.sequence;
        if (seq < last && last - seq < 100)
            return;
        if (last < seq) {
            s32 wrapped = seq - 256;
            if (last - wrapped < 100)
                return;
        }
        q->head->packet = *packet;
        return;
    }
    prev = NULL;
    wrapped = seq - 256;
    for (next = q->head; next; next = next->next) {
        s32 current = next->packet.sequence;
        if (current == seq)
            return;
        if (!((seq < current && current - seq < 100) || (current < seq && current - wrapped < 100)))
            break;
        if (next == q->current)
            break;
        prev = next;
    }
    for (i = 0; i < 16; i++) {
        if (!q->entries[i].used) {
            entry = &q->entries[i];
            entry->used = 1;
            entry->prev = prev;
            entry->packet = *packet;
            if (!prev) {
                entry->next = q->head;
                q->head->prev = entry;
                q->head = entry;
            } else {
                entry->next = next;
                prev->next = entry;
                if (next)
                    next->prev = entry;
            }
            break;
        }
    }
    q->count++;
    if (!q->current) {
        next = q->head;
        while (next->next)
            next = next->next;
        startPacket(q, next);
    }
}
