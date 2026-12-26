#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s16 field0;
    s16 field2;
    s16 count;
    s16 field6;
    s32 packedRank;
    u8 pad0C[12];
} RankView;

extern RankView message_queue;
extern char D_00222110;
extern s32 int_wrap_range(char *unused, s32 index, s32 lower, s32 upper);

/* Walks back from a queue slot to find where an event of the given rank belongs, and returns
   that slot. */
s32 message_queue_find_insert_slot(s32 index, s16 rank)
{
    s32 i = 1;


    if (i < message_queue.count) {
        do {
            s32 next = int_wrap_range(&D_00222110, index - 1, 0, 15);
            if (rank >= ((&message_queue)[next].packedRank >> 30)) {
                return index;
            }
            i++;
            index = next;
        } while (i < message_queue.count);
    }
    return index;
}
