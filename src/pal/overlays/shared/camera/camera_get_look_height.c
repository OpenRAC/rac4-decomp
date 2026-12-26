#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x434];
    f32 scale;
    u8 pad438[0x38];
} Player;

extern u8 mp_players_pal[];

/* Return the active player's scale or the linked object's constant scale. */
f32 camera_get_look_height(const void *object)
{
    u8 *context;
    u8 *payload;
    f32 result;

    context = *(u8 **)((const u8 *)object + 0x130);
    if (context != NULL) {
        if (*(u8 *)(context + 0x266D) != 0) {
            u32 index = *(const u32 *)((const u8 *)object + 0x12C);
            return ((Player *)mp_players_pal)[index].scale;
        }
        payload = *(u8 **)(context + 0x2EF4);
        if (payload != NULL) {
            result = 1.5184364f;
            if (*(s16 *)(*(u8 **)(payload + 0x2B0) + 0xBC) != 0x2054) {
                result = 1.1100293f;
            }
            return result;
        }
        return 1.1100293f;
    }
    return 1.1100293f;
}
