#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern f32 timed_turner_get_progress(void *);
extern u32 color_mix_pal(u32, u32, f32);

typedef struct {
    u8 pad00[0x20];
    u8 mode;
    u8 pad21[0x31 - 0x21];
    u8 active;
    u8 pad32[0x60 - 0x32];
    u32 color;
} Target;

/* Pulses the target's colour, dimming it as it is depleted. */
void timed_turner_update_color(Target *object) {
    f32 charge;
    u32 from, to;

    if (object->active == 0)
        return;

    charge = timed_turner_get_progress(object);
    if (charge < 1.0f)
        charge *= 0.65f;
    if (object->mode != 6 && object->mode != 3) {
        from = color_mix_pal(0xFF7FFF7F, 0xFF00FF00, charge);
        to = color_mix_pal(0x4F4F4F4F, 0x4F004F00, charge);
    } else {
        from = color_mix_pal(0x1F, 0x2F2F2F2F, charge);
        to = color_mix_pal(0x1F, 0x1F1F1F1F, charge);
    }
    object->color = color_mix_pal(from, to, fabs_asm(1.0f - (f32)(game_frame_count % 50) / 25.0f));
}
