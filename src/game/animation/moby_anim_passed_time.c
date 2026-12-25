/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x48];
    f32 f48;
} Arg_4845B8;

f32 func_00484598(Arg_4845B8 *);

/* Returns 1 when the animation passed the given time during the last step, judging by the
   current time and half the animation speed, in either direction. */
s32 moby_anim_passed_time(Arg_4845B8 *moby, f32 time) {
    f32 now = func_00484598(moby);
    f32 speed = moby->f48;
    s32 time_fixed = (s32)(time * 4096.0f + 0.5f);
    s32 now_fixed = (s32)(now * 4096.0f + 0.5f);
    s32 previous_fixed = (s32)((now - speed * 0.5f) * 4096.0f + 0.5f);
    s32 pass;
    if (speed < 0.0f) {
        if (time_fixed < now_fixed) goto fail;
        pass = time_fixed < previous_fixed;
    } else {
        if (time_fixed > now_fixed) goto fail;
        pass = time_fixed > previous_fixed;
    }
    if (!pass) goto fail;
    return 1;
fail:
    return 0;
}
