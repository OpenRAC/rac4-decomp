#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad[80];
    u8 *current_camera;
    u8 pad2[1036];
} PlayerCamera;
extern u8 D_0022E010[];
extern PlayerCamera D_0022CA80[];

/* For a player's camera of kind 0, sets the look height target and speed; when flag is set the
   target is relative to the player's current height value. */
void camera_set_look_height(s32 player, s32 relative, f32 height, f32 speed)
{
    u8 *e = (u8 *)D_0022CA80 + player * 0x470;
    u8 *p = *(u8 **)(e + 0x50);
    if (*(s16 *)(p + 134) == 0) {
        u8 *q = *(u8 **)(p + 112);
        u8 *r = q + 0x60;
        *(s16 *)(r + 0xFA) = 1;
        *(f32 *)(r + 0xD8) = speed;
        if (relative) {
            u8 *f = (u8 *)D_0022E010 + player * 0xB0;
            u8 *s = *(u8 **)(f + 0x70);
            *(f32 *)(r + 0xD4) = *(f32 *)(s + 0x130) + height;
        } else {
            *(f32 *)(r + 0xD4) = height;
        }
    }
}
