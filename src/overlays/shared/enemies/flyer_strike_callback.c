#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct FlyerStrikeVars {
    u8 pad0[0x6C];
    u16 flags;
    u8 pad6E[0xB5];
    u8 action_handle;
    u8 pad124[0x22C];
    u8 strike_damage;
    u8 pad351[0x187];
    s32 strike_timer;
    u8 pad4DC;
    u8 x4DD;
} FlyerStrikeVars;

typedef struct Moby {
    u8 pad0[0xAC];
    FlyerStrikeVars *pvars;
} Moby;

typedef struct StrikeTraceResult {
    u8 pad0[0x18];
    s32 hit_moby;
} StrikeTraceResult;

extern StrikeTraceResult trace_result;

extern s32 timer_tick(s32 *p);
extern s32 moby_joint_world_position(Moby *m, s32 i, u128 *out);
extern s32 moby_set_state(Moby *m, s32 a, s32 b);
extern s32 moby_get_target_flags(s32 a);
extern s32 moby_start_action(Moby *m, s32 a, void *fn, s32 b, s32 c, s32 d, f32 f);
extern s32 moby_stop_action(Moby *m, s32 mode, s32 tmp);
extern s32 moby_set_time_scale(Moby *m, s32 a, f32 f);
extern s32 coll_test_sphere(u128 *v, s32 a, Moby *m, u128 *w, f32 f);
extern void damage_record_init_level(void *out, Moby *m, s32 a, f32 f);
extern s32 flyer_circle_target(void);

/* Action callback of the strike: on start sets a 100 frame timer, each frame tests four joints
   for a hit and on a hit starts the circling action, and on end restores the animation speed.
   Returns 1. */
s32 flyer_strike_callback(Moby *moby, s32 event) {
    u128 buf[3];
    u128 pos;
    FlyerStrikeVars *pvars;
    s32 i;

    pvars = moby->pvars;
    switch (event) {
    case 0:
        pvars->strike_timer = 0x64;
        moby_set_time_scale(moby, 0x14, 0.0f);
        break;
    case 1:
        if (timer_tick(&pvars->strike_timer) != 0) {
            moby_stop_action(moby, pvars->action_handle, 0);
            moby_set_state(moby, 3, -1);
        }
        damage_record_init_level(buf, moby, (pvars->flags & 0x1000) ? 0x800 : event, (f32)pvars->strike_damage);
        for (i = 0; i < 4; i++) {
            moby_joint_world_position(moby, i, &pos);
            if (coll_test_sphere(&pos, 0, moby, buf, 0.3f) != 0 && trace_result.hit_moby != 0
                && (moby_get_target_flags(trace_result.hit_moby) & 7) != 0) {
                pvars->x4DD = 0;
                moby_start_action(moby, 4, (void *)flyer_circle_target, 0, 0, 0, 0.0f);
                break;
            }
        }
        break;
    case 4:
        moby_set_time_scale(moby, 0, 1.0f);
        pvars->x4DD = 0;
        break;
    }
    return 1;
}
