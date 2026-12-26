#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u32 moby_array;
extern u32 moby_list_end;
extern s32 is_online_game;
extern s32 moby_class_is_crate(s32);

/* Validate in order, with two successful predicate arms and one failure exit. */
s32 moby_is_crate(void *arg0)
{
    u8 *payload;

    if (arg0 == NULL)
        return 0;
    if ((u32)arg0 >= moby_array &&
        (u32)arg0 <= moby_list_end) {
        if (is_online_game == 1) {
            payload = *(u8 **)((u8 *)arg0 + 0x24);
            if (payload != NULL && payload[0x46] == 9)
                return 1;
        } else {
            if (moby_class_is_crate(*(s16 *)((u8 *)arg0 + 0xBC)) != 0)
                return 1;
        }
    }
    return 0;
}
