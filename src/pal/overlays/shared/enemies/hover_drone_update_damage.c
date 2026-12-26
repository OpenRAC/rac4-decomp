#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s64 hover_drone_is_destroyed(s32);
extern s32 moby_handle_hit(void *);
extern s32 sound_play_moby(s32, s32, void *);
extern void moby_update_tint(u8 *, u8 *);
extern u8 moby_get_jump_state(void *);
extern void moby_set_state(void *, u8, s32);
/* Two forwarding wrappers lead to `moby_marker_fill_entry_level` in each level. */
extern void recent_weapons_try_add_level(u8 *, s32, s32);
extern s32 target_list_update(void *);
extern void frame_queue_push_ntsc(s32);
extern void hover_drone_set_height_offset(void *);
extern s32 timer_tick_short(s16 *);
extern void moby_set_far_drawing(void *, f32, f32, f32);

/* Update health, animation state and the saved position for an active object. */
void hover_drone_update_damage(u8 *obj)
{
    u8 *vars = *(u8 **)(obj + 0xAC);
    s32 old;
    s32 state;

    if (hover_drone_is_destroyed((s32)obj))
        return;
    old = (s32)*(f32 *)(vars + 0x280);
    if (moby_handle_hit(obj))
        sound_play_moby(8, 0, obj);
    if (*(f32 *)(vars + 0x280) < (f32)old && *(f32 *)(vars + 0x280) > 0.0f)
        sound_play_moby(8, 0, obj);
    moby_update_tint(obj, NULL);
    if (vars[0x60D] && vars[0x60F]) {
        f32 limit = *(s32 *)(vars + 0x284) - *(s16 *)(vars + 0x608);
        if (*(f32 *)(vars + 0x280) <= limit)
            *(f32 *)(vars + 0x280) = limit;
    }
    state = moby_get_jump_state(obj);
    if (state && state < 5) {
        if (vars[0x60D]) {
            if (obj[0x69] != 5)
                moby_set_state(obj, 0x10, 5);
        } else if (obj[0x69] != 9) {
            moby_set_state(obj, 0x23, 9);
        }
    }
    *(s32 *)(vars + 0x2F4) = vars[0x60D] ? 0x1FFF800 : -1;
    if (vars[0x60C])
        recent_weapons_try_add_level(obj, 17, -1);
    else
        recent_weapons_try_add_level(obj, 5, -1);
    target_list_update(obj);
    frame_queue_push_ntsc((s32)obj);
    hover_drone_set_height_offset(obj);
    vars[0x482] = 0;
    if (!vars[0x60D] && !vars[0x616] && *(s32 *)(vars + 0x140)) {
        *(vu0_q *)(vars + 0x590) = *(vu0_q *)(obj + 0x10);
        vars[0x616] = 1;
    }
    timer_tick_short((s16 *)(vars + 0x5E4));
    moby_set_far_drawing(obj, 32.0f, -1.0f, 0.0f);
}
