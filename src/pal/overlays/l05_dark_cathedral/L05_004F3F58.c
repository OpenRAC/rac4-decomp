/* cflags: -mno-split-addresses */
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

extern PalEffectQuad zero_vector;
extern s64 flying_rider_is_destroyed(u8 *);
extern f32 moby_get_time_scale(void *);
extern void moby_damage_queue_hit_default_direction(u8 *, f32, s32, s32, PalEffectQuad);
extern s32 moby_handle_hit(void *);
extern void moby_update_tint(u8 *, u8 *);
extern s32 sound_play_class_on_moby(s32, s32, u8 *, s32);
extern void flying_rider_destroy(u8 *);
extern void func_L01_005AC970(u8 *, s32, s32);
extern s32 target_list_update(void *);
extern PalEffectQuad vector_lerp(PalEffectQuad, PalEffectQuad, f32);

void func_L05_004F3F58(u8 *p)
{
    u8 *s, *other;
    u64 state;

    if (flying_rider_is_destroyed(p))
        return;

    s = *(u8 **)(p + 0xAC);
    if (moby_get_time_scale(p) == 0.0f)
        moby_damage_queue_hit_default_direction(p, (f32)*(s32 *)(s + 0x284), *(s32 *)(s + 0x298), 0x800, (PalEffectQuad)0);
    moby_handle_hit(p);
    moby_update_tint(p, NULL);

    state = *(u32 *)(s + 0x3A0);
    if (state == 0x10001UL)
        sound_play_class_on_moby(1, 0, p, 0x2125);

    if (*(f32 *)(s + 0x280) <= 0.0f) {
        PalEffectQuad origin = *(PalEffectQuad *)(*(u8 **)(s + 0x450) + 0x10);
        explosion_spawn(origin, PAL_COLORED_EFFECT_ARGS(1.0f), zero_vector);
        sound_play_class_on_moby(2, 0, p, 0x2125);
        flying_rider_destroy(p);
    } else {
        func_L01_005AC970(p, 5, -1);
        target_list_update(p);
        if (!s[0x47D]) {
            other = *(u8 **)(s + 0x470);
            if (other) {
                *(PalEffectQuad *)(s + 0x440) = *(PalEffectQuad *)(other + 0x440);
                s[0x47D] = 1;
            }
        } else if ((other = *(u8 **)(s + 0x470))) {
            *(PalEffectQuad *)(s + 0x440) = vector_lerp(
                *(PalEffectQuad *)(other + 0x440), *(PalEffectQuad *)(s + 0x440), 0.88f);
        }
    }
}
