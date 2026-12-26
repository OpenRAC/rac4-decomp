/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 type;
    u8 reverb_delay;
    u8 reverb_feedback;
    u8 active;
    s32 size;
} SoundBoxVars;

extern s32 is_multiplayer;
extern s32 current_level;
extern s32 level_asset_load[];
extern s32 *hero_count_ptr;
extern u8 *local_hero_get(s32);
extern s32 vector_all_xyz_below(vu0_q, f32);
extern void sound_set_reverb_level(u8 *, s32, s32, s32, s32);

static __inline__ vu0_q vu0_abs(vu0_q v) {
    __asm__("vabs.xyz %0, %0" : "+j"(v));
    return v;
}

static __inline__ s32 in_box(vu0_q v, vu0_q *p) { *p = v; return vector_all_xyz_below(vu0_abs(v), 1.00001001f); }

/* Sets the sound effect of a box zone: everywhere on some maps, else by the player's depth in the box. */
void sound_box_effect_update(u8 *zone) {
    SoundBoxVars *vars = *(SoundBoxVars **)(zone + 8);
    s32 level_limit = is_multiplayer == 1 ? 60 : 20;
    s32 level = current_level;
    s32 depth;
    if (level > level_limit) {
        level -= 20;
    }
    if ((level == 15 && level_asset_load[0] != 4) || (level == 14 && level_asset_load[0] == 3) || (level == 5 && level_asset_load[0] == 7) || level == 41) {
        sound_set_reverb_level(0, vars->type, vars->size, vars->reverb_delay, vars->reverb_feedback);
        return;
    }
    if (*hero_count_ptr < 2) {
        vu0_q local = vu0_sub_xyz(*(vu0_q *)(local_hero_get(0) + 0xA0), *(vu0_q *)(zone + 0x40));
        local = vu0_set_w(local, vu0_w_bits(0));
        local = vu0_turn(local, (vu0_q *)(zone + 0x50));
        if (in_box(local, &local)) {
            depth = (f32)vars->size * ((vec_x(local) + 1.0f) * 0.5f);
            if (vars->size < depth) {
                depth = vars->size;
            }
            sound_set_reverb_level(zone, vars->type, depth, vars->reverb_delay, vars->reverb_feedback);
            vars->active = 1;
        } else if (vars->active != 0) {
            if (vec_x(local) > 0.0f) {
                sound_set_reverb_level(0, vars->type, vars->size, vars->reverb_delay, vars->reverb_feedback);
            } else {
                sound_set_reverb_level(zone, 0, 0, 0, 0);
            }
            vars->active = 0;
        }
    }
}
