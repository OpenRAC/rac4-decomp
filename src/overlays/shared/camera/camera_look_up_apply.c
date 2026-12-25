#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[1036];
    f32 f1036;
    u8 pad1[1136 - 1040];
} Ent_522628;
extern Ent_522628 cameras[];
extern void camera_set_look_height(f32 a, f32 b, s32 a0, s32 a1);
extern void camera_look_up_decay(void);
extern void func_L01_00535298(s32 a0, void (*cb)(void));

/* While the player's look-up weight is non-zero, raises the follow camera's look height by 0.35
   times the weight and queues the decay. From rac3-decomp's func_L03_003DA058. */
void camera_look_up_apply(s32 player) {
    Ent_522628 *camera = cameras + player;
    f32 weight = camera->f1036;
    if (weight != 0.0f) {
        camera_set_look_height(weight * 0.35f + 0.0f, 0.005f, player, 1);
        func_L01_00535298(player, camera_look_up_decay);
    }
}
