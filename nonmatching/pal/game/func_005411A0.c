/* Not matching yet. SIZE ours 256 / disc 260.
 * Reproduce with
 * python tools/check_func.py --version pal func_005411A0 nonmatching/pal/game/func_005411A0.c --diff
 */
#include "common.h"

typedef struct {
    u32 id;
    s32 flags;
} PlayerTarget;

extern u8 *D_003367B8[10];

static inline u8 player_has_target(u8 *player)
{
    PlayerTarget *target;
    s32 active = 0;

    if (*(s32 *)(player + 0x25CC) != 0x9B) {
        target = *(PlayerTarget **)(player + 0x2F28);
        if (target != NULL)
            active = target->flags != 0;
    }
    return active;
}

u32 func_005411A0(const u32 *packed)
{
    u32 id = *packed;
    u32 selector = id & 0xFFF;
    s32 index = 0;
    s32 ordinal = -1;
    u32 count = 0;
    u8 *player;

    if ((id & 0xF0000000U) != 0xF0000000U)
        selector += id >> 28;
    for (index = 0; index < 10; index++) {
        player = D_003367B8[index];
        if (player != NULL)
            count += player_has_target(player);
    }
    if (count == 0)
        return 0;
    selector %= count;
    for (index = 0; index < 10; index++) {
        player = D_003367B8[index];
        if (player != NULL && player_has_target(player) &&
            ++ordinal == selector)
            return (*(PlayerTarget **)(player + 0x2F28))->id;
    }
    return 0;
}
