#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    int mode, age, id, index, line, record, f18;
    unsigned int handle;
    short wait, duration, delay;
    unsigned char active, pending;
} MessageState;
extern MessageState message_state[];
extern short message_queue[];
/* Resets the current message and empties the message queue. */
void message_reset(void)
{
    message_state[0].mode = 0;
    message_state[0].age = 0;
    message_state[0].id = -1;
    message_state[0].index = -1;
    message_state[0].record = -1;
    message_state[0].handle = 0xFFFFFFFFu;
    message_state[0].wait = 0x78;
    message_state[0].active = 0;
    message_state[0].pending = 0;
    message_state[0].delay = 0;
    message_state[0].duration = 0;
    message_queue[0] = 0;
    message_queue[1] = 0;
    message_queue[2] = 0;
}
