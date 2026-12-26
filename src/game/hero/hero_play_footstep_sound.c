#include "common.h"
#include "names/game.h"

extern s32 sound_play_table_entry(s32 a0, s32 a1, s32 a2, s32 a3, void *a4, s32 a5);

/* When enabled, plays the surface sound for the given surface and foot on the hero's moby, with
   a second variant under some conditions; the last argument is rescaled by 1024/30. */
void hero_play_footstep_sound(u8 *hero, s32 surface, s32 foot, s32 enabled, s32 arg4) {
    u8 *p;
    u16 variant;
    if (enabled != 0) {
        variant = 0;
        p = *(u8 **)(hero + 0x2340);
        if (p != 0) {
            if (*(u16 *)(p + 0x74) == 1) {
                if (*(s16 *)(hero + 0x2F8) != 0) variant = 1;
            }
        }
        arg4 = (arg4 << 10) / 30;
        sound_play_table_entry(surface, foot, variant, 0, *(void **)(hero + 0x2EF0), arg4);
    }
}
