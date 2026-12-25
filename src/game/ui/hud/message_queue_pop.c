#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s16 current;
    u8 pad02[2];
    u16 remaining;
} State;

extern State message_queue[];

extern u32 message_queue_next_index(void);

/* Drops the oldest queued message. */
void message_queue_pop(void)
{
    message_queue[0].current = message_queue_next_index();
    message_queue[0].remaining--;
}
