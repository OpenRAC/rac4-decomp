#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x18];
    s32 unlocked;
    u8 pad1C[0xA];
    u8 flag;
    u8 pad27[0xF];
    s16 limit;
} ShopProgress;

extern ShopProgress player_progress;

/* Check the shop's always available IDs, progress limit and unlock mask. */
s32 skin_menu_skin_is_unlocked(s32 id)
{
    const ShopProgress *progress;

    if (id == 0 || id == 5) {
available:
        return 1;
    }

    progress = &player_progress;
    if (progress->limit >= id)
        goto available;
    if (id < 5 && progress->flag)
        return 1;
    return (player_progress.unlocked >> id) & 1;
}
