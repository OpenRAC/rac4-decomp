#include "common.h"
#include "names/levels.h"

typedef struct V_00453820 {
    u8 pad0[0x170];
    s32 group_index;
    s32 required_mask;
    s32 done_mask;
    u8 pad17C[0x19C - 0x17C];
    s32 delay_frames;
    u8 pad1A0[0x1DC - 0x1A0];
    u8 is_active;
} V_00453820;

typedef struct A_00453820 {
    u8 pad0[0xAC];
    V_00453820 *pvars;
} A_00453820;

extern s32 moby_group_count_list_entries(s32);
extern s32 word_bit_count(s32);
extern s32 spawn_wave_count_members(V_00453820 *, s32);

/* Returns how far an objective has come: its done parts, less the objects still counted against
   it at half weight, over all its parts. Returns 0 when it is missing, delayed or inactive and 1
   when it has no parts. */
f32 objective_get_progress(A_00453820 *moby) {
    V_00453820 *vars;
    s32 required_count;
    s32 done_count;
    s32 remaining_count;
    s32 group_count;

    done_count = 0;
    required_count = 0;
    vars = moby->pvars;
    remaining_count = 0;
    if (vars == NULL || vars->delay_frames > 0 || vars->is_active == 0) {
        return 0.0f;
    }
    if (vars->required_mask != 0) {
        done_count = word_bit_count(vars->done_mask);
        required_count = word_bit_count(vars->required_mask);
        remaining_count = spawn_wave_count_members(vars, -1);
    }
    if (vars->group_index != -1) {
        group_count = moby_group_count_list_entries(vars->group_index);
        required_count += group_count;
        if (vars->is_active != 0) {
            done_count += group_count;
        }
    }
    if (required_count <= 0) {
        return 1.0f;
    }
    return (2.0f * done_count - remaining_count) / (2.0f * required_count);
}
