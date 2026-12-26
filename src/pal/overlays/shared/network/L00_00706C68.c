#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern u8 *player_get(s32 id);
extern void copy_aligned(void *, const void *, u32);
extern s32 level_game_time_pal[];

/* Save the latest message and timestamp for a player with a live link. */
s32 func_L00_00706C68(s32 unused0, s32 unused1, s32 unused2, const u8 *msg)
{
    u8 *obj = player_get(msg[0]);
    s64 ok = 0;

    if (obj != NULL && *(s32 *)(obj + 0x25CC) != 0x9B && *(u8 **)(obj + 0x2F28) != NULL) {
        s32 b = *(u32 *)(*(u8 **)(obj + 0x2F28) + 4) != 0;
        ok = b;
    }
    if ((ok & 0xFF) != 0) {
        copy_aligned(obj + 0x2F2C, msg, 0x1C);
        *(s32 *)(obj + 0x2F48) = level_game_time_pal[0];
    }
    return 0x1C;
}
