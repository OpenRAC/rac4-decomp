/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/level_11.h"
#include "names/resident_data.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern s32 game_frame_count;
extern s32 D_0022249C;
extern s32 func_L11_003FEB88(void);
extern void callback_list_append(void *, void (*)(void *), void *);
s32 meteor_list_head = 0;
s32 D_00220EA4 = 0;

/* Clamps the object's weight to 0..1 and links it into this frame's list, registering the list walker once per frame. */
void func_L11_003FEBC8(s32 a0)
{
    s32 p = *(s32 *)(a0 + 172);

    *(f32 *)(p + 96) = MAX(0.0f, MIN(1.0f, *(f32 *)(p + 96)));
    if (game_frame_count != D_00220EA4) {
        D_00220EA4 = game_frame_count;
        meteor_list_head = a0;
        *(s32 *)(p + 100) = 0;
        callback_list_append(&D_0022249C, (void (*)(void *))func_L11_003FEB88, 0);
    } else {
        *(s32 *)(p + 100) = meteor_list_head;
        meteor_list_head = a0;
    }
}
