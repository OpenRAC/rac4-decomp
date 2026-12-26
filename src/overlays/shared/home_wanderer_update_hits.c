#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x20];
    u8 state;
} Moby;

extern void frame_queue_push(void *);
extern s32 sound_play_moby(s32, s32, void *);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);
extern s32 moby_handle_hit(void *);

/* Update a non-final object, conditionally start effect 2, and queue it. */
s32 home_wanderer_update_hits(Moby *object) {
    if (object->state == 2) {
        return 0;
    }
    if (moby_handle_hit(object) != 0) {
        sound_play_moby(2, 0, object);
    }
    moby_set_far_drawing(object, 32.0f, -1.0f, 0.0f);
    frame_queue_push(object);
    return 0;
}
