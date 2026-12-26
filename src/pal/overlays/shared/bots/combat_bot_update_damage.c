/* cflags:  */
#include "names/pal/game.h"
#include "names/pal/levels.h"
typedef unsigned char u8;
typedef unsigned int u32;
typedef int u128 __attribute__((mode(TI)));
extern int combat_bot_is_down(void *);
extern int combat_bot_refresh_has_target(void *);
extern void combat_bot_respawn(void *);
extern void combat_bot_start_spawn_effect(void *);
extern int moby_handle_hit(void *);
extern void moby_update_tint(void *, int);
extern void sound_play_moby_pal(int, int, void *);
extern int moby_get_jump_state_pal(void *);
extern void func_00474368(void *, int, int);
extern void recent_weapons_try_add_level(void *, int, int);
extern void target_list_update(void *);
extern void frame_queue_push(void *);
extern void timer_tick_short(void *);
void combat_bot_update_damage(void *arg) {
    u8 *p = (u8 *)arg;
    u8 *q = *(u8 **)(p + 0xac);
    if (combat_bot_is_down(arg)) {
        if (q[0x458] && q[0x45a] && combat_bot_refresh_has_target(arg)) {
            combat_bot_respawn(arg);
            combat_bot_start_spawn_effect(arg);
        }
    } else {
        float f = *(float *)(q + 0x280);
        int v = moby_handle_hit(arg);
        moby_update_tint(arg, 0);
        if (!v && *(float *)(q + 0x280) < f) sound_play_moby_pal(20, 0, arg);
        if ((u32)(p[0x69] - 6) >= 2 && moby_get_jump_state_pal(arg)) func_00474368(arg, 19, 6);
        recent_weapons_try_add_level(arg, 5, -1);
        target_list_update(arg);
        frame_queue_push(arg);
        q[0x482] = 0;
        if (!q[0x4d8] && *(int *)(q + 0x140)) {
            *(u128 *)(q + 0x490) = *(u128 *)(p + 0x10);
            q[0x4d8] = 1;
        }
        timer_tick_short(q + 0x4d4);
    }
}
