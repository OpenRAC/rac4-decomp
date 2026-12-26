/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_11.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern s32 game_frame_count;
extern s32 draw_callbacks;
extern s32 meteor_draw_all(void);
extern void callback_list_append(void *, void (*)(void *), void *);
s32 meteor_list_head = 0;
s32 meteor_queue_last_frame = 0;

/* Clamps the object's weight to 0..1 and links it into this frame's list, registering the list walker once per frame. */
void meteor_queue_draw(s32 a0)
{
    s32 p = *(s32 *)(a0 + 172);

    *(f32 *)(p + 96) = MAX(0.0f, MIN(1.0f, *(f32 *)(p + 96)));
    if (game_frame_count != meteor_queue_last_frame) {
        meteor_queue_last_frame = game_frame_count;
        meteor_list_head = a0;
        *(s32 *)(p + 100) = 0;
        callback_list_append(&draw_callbacks, (void (*)(void *))meteor_draw_all, 0);
    } else {
        *(s32 *)(p + 100) = meteor_list_head;
        meteor_list_head = a0;
    }
}
