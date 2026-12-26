#include "common.h"
#include "names/levels.h"
/* For hero animations 11, 16 and 17 returns 1; for 16 and 17 it also gives a pitch of -85
   degrees once the value at +0x658 passes 25. Returns 0 and a zero angle for any other
   animation. */
s32 hero_anim_item_pitch(const u8 *hero, s32 anim_id, f32 *pitch)
{
    *pitch = 0.0f;
    switch (anim_id) {
    case 11:
        return 1;
    case 16:
    case 17:
        if (25.0f < *(const f32 *)(hero + 0x658))
            *pitch = -1.48352981f;
        return 1;
    }
    return 0;
}
