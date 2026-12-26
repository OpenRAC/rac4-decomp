#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct Vars {
    u8 pad0[0x104];
    Moby *x104;
} Vars;

struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x10];
    u8 x31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x33];
    u8 state_type;
    u8 pad6A[0x42];
    Vars *pvars;
};

s32 control_boss_light = 0;
extern s32 game_state;
extern s32 game_frame_count;
extern int draw_callbacks;

extern void func_L15_004D9150(Moby *m);
extern void point_light_remove(s32 h);
extern s32 func_L00_005A1078(void);
extern void control_boss_switch_group(Moby *m, s32 a, s32 b);
extern void control_boss_update_parts(Moby *m);
extern void control_boss_closeup_camera(Moby *m);
extern void control_boss_clear_preview(Moby *m, s32 a);
extern void control_boss_update_attacks(Moby *m);
extern void control_boss_update_form_two(Moby *m);
extern void control_boss_death_update(Moby *m);
extern void control_boss_update_common(Moby *m);
extern void callback_list_append_pal(void *, void (*)(), Moby *);
extern void beam_gun_puffs_update();
extern void beam_gun_sparks_update();
extern void spark_pool_update_all();

// Per-frame update of a moby: hides it and its child at vars+0x104 while func_L00_005A1078 is set or the `game_state`/D_0021DE40 checks fail, otherwise shows them and runs the action for m->x69.
void control_boss_update(Moby *m) {
    Vars *v;
    Vars *w;

    func_L15_004D9150(m);
    if (control_boss_light != 0 && m->state != 3) {
        point_light_remove(control_boss_light);
        control_boss_light = 0;
    }
    if (func_L00_005A1078() != 0 || game_state == 2 || game_state == 1 || game_frame_count < 50) {
        m->x31 = 0;
        m->mode_flags |= 1;
        v = m->pvars;
        v->x104->mode_flags |= 1;
        v->x104->x31 = 0;
        control_boss_switch_group(m, 0, 1);
        control_boss_update_parts(m);
        control_boss_closeup_camera(m);
        return;
    }
    m->x31 = 1;
    m->mode_flags &= 0xFFFE;
    w = m->pvars;
    w->x104->mode_flags &= 0xFFFE;
    w->x104->x31 = 1;
    switch (m->state_type) {
    case 1:
        control_boss_switch_group(m, 1, 1);
        control_boss_clear_preview(m, 1);
    case 3:
        control_boss_update_attacks(m);
        break;
    case 2:
        control_boss_update_form_two(m);
        break;
    case 4:
        control_boss_death_update(m);
        break;
    }
    control_boss_update_common(m);
    callback_list_append_pal(&draw_callbacks, beam_gun_puffs_update, m);
    callback_list_append_pal(&draw_callbacks, beam_gun_sparks_update, m);
    callback_list_append_pal(&draw_callbacks, spark_pool_update_all, m);
}
