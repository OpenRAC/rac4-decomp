#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad00[0x84];
    s32 values[0];
} State;

extern State ui_ranked_list;

/* Returns word index of the array at 0x84 of `ui_ranked_list`, the sorted entry pointers of the ranked
   list. */
s32 ui_ranked_list_get(s32 index)
{
    return ui_ranked_list.values[index];
}
