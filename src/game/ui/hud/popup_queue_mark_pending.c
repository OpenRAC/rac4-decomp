#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct {
    int id, value;
} Entry;
typedef struct {
    char pad[8];
    Entry entries[10];
    int write, read;
} Queue;
extern unsigned int tip_seen_bits[];
/* Sets the bit for every id still waiting in the popup queue in the bit array at `tip_seen_bits`. */
void popup_queue_mark_pending(Queue *queue)
{
    int i = queue->read;
    while (i != queue->write) {
        int id = queue->entries[i].id;
        if (id >= 0)
            tip_seen_bits[(unsigned int)id >> 5] |= 1u << (id & 31);
        i = (i + 1) == 10 ? 0 : i + 1;
    }
}
