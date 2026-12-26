#include "common.h"
#include "pal/object_callback.h"
#include "names/pal/game.h"
#include "names/pal/level_10.h"
#include "names/pal/levels.h"

extern PalObjectCallbackNode *draw_callbacks;
extern void path_ship_draw_flames_l10(void *object);

typedef struct {
    u8 pad[0x450];
    u8 timer;
    u8 pad451;
    u8 remaining[2];
} TorvalMobyTimers;

void ship_flames_tick(void *moby, u8 *state) {
    TorvalMobyTimers *timers = (TorvalMobyTimers *)state;
    u8 count;
    u8 *end;
    void *obj;

    count = timers->timer;
    if (count != 0) {
        end = timers->remaining + 2;
        timers->timer = count - 1;
        state = timers->remaining;
        do {
            if (*state != 0) {
                *state -= 1;
            }
            state += 1;
        } while ((s32)state < (s32)end);
    }
    obj = moby;
    callback_list_append_pal(&draw_callbacks, path_ship_draw_flames_l10, obj);
}
