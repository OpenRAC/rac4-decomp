#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"
typedef struct {
    u8 pad[8];
    s32 total;
    u8 pC[8];
    f32 snapshot;
    u8 p18[0x18];
    s32 base, pad34, amount;
} State;
typedef struct {
    u8 pad[0x2fb8];
    u8 flag;
    s32 value;
} Object;
typedef struct {
    s16 cost, pad;
} Tier;
extern State player_progress;
extern Tier xp_level_table[];
void xp_bar_refresh(Object *obj) {
    s32 sum, i, high, mid;
    Tier *tier;
    if (!player_progress.base || !player_progress.amount)
        player_progress.snapshot = player_progress.total;
    obj->flag = 0;
    obj->value = 0;
    tier = xp_level_table;
    sum = 0;
    i = 0;
    do {
        if (i < 40)
            sum += tier->cost;
        else if (i < 90)
            sum += (i + 35) * 40;
        else
            sum += (i - 40) * 100;
        if (sum > player_progress.total)
            break;
        player_progress.amount = sum;
        i++;
        tier++;
    } while (i < 999);
    player_progress.amount = sum - player_progress.amount;
    player_progress.base = (s32)player_progress.snapshot;
}
