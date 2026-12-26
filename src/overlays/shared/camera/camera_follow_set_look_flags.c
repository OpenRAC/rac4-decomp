#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad[80];
    u8 *current_camera;
    u8 pad2[1036];
} PlayerCamera;
extern PlayerCamera D_0022CA80[];

/* Sets bits in the look flags of a player's camera of kind 0; -1 sets bits 0 and 1. */
void camera_follow_set_look_flags(s32 player, s32 axes) {
    u8 *camera = ((u8 *)&D_0022CA80) + player * 1136;
    u8 *o = *(u8 **)(camera + 80);
    if (*(s16 *)(o + 134) == 0) {
        u8 *p = *(u8 **)(o + 112) + 0x1E0;
        if (axes == -1) {
            *(u32 *)(p + 0x10) |= 3;
        } else {
            *(u32 *)(p + 0x10) |= axes;
        }
    }
}
