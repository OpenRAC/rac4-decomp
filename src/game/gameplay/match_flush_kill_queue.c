#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u8 data[0x18]; } Entry;
extern void match_record_kill(Entry *);
extern Entry queued_kills[];
s32 queued_kill_count = 0;

/* Records every queued kill and empties the queue. */
void match_flush_kill_queue(void) {
    s32 i;
    for (i = 0; i < queued_kill_count; i++) {
        match_record_kill(&queued_kills[i]);
    }
    queued_kill_count = 0;
}
