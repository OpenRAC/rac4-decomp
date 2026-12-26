#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 is_online_game;
typedef struct {
    char pad[0x18];
    f32 a, b;
} Object;
/* Returns 1 once both sizes at offsets 0x18 and 0x1C have reached their full values (3.5 and
   1.6, or 2.2 and 1.2 when `is_online_game` is 1). */
s32 homing_device_is_full_size(Object *pvars)
{
    if (is_online_game == 1)
        return pvars->a >= 2.2f && pvars->b >= 1.2f;
    return pvars->a >= 3.5f && pvars->b >= 1.6f;
}
