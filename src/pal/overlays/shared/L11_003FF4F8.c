/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_11.h"
#include "names/pal/resident_data.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern s32 game_frame_count;
extern s32 D_0022251C;
extern s32 func_L11_003FF4B8(void);
extern void callback_list_append(void *, void (*)(void *), void *);
s32 meteor_list_head = 0;
s32 D_00220F54 = 0;

/* Clamps the object's weight to 0..1 and links it into this frame's list, registering the list walker once per frame. */
void func_L11_003FF4F8(s32 a0)
{
    s32 p = *(s32 *)(a0 + 172);

    *(f32 *)(p + 96) = MAX(0.0f, MIN(1.0f, *(f32 *)(p + 96)));
    if (game_frame_count != D_00220F54) {
        D_00220F54 = game_frame_count;
        meteor_list_head = a0;
        *(s32 *)(p + 100) = 0;
        callback_list_append(&D_0022251C, (void (*)(void *))func_L11_003FF4B8, 0);
    } else {
        *(s32 *)(p + 100) = meteor_list_head;
        meteor_list_head = a0;
    }
}
