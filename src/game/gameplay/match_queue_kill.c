#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 queued_kill_count = 0;
typedef struct KillRecord {
    char data[0x18];
} KillRecord;
extern KillRecord queued_kills[];
extern void copy_aligned(void *, const void *, s32);

/* Appends a 0x18-byte kill record to the queue. */
void match_queue_kill(const void *kill)
{
    copy_aligned(&queued_kills[queued_kill_count], kill, 0x18);
    queued_kill_count++;
}
