#include "common.h"
#include "names/levels.h"

extern f32 func_L00_005E61D0(void);
extern void hover_drone_read_loadout(u8 *arg0);
extern void hover_drone_place_at_start(void *arg0);
extern void func_L01_004B76B8(void *arg0);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void joint_layer_update(void *, void *, s32, f32, f32);
extern void moby_unit_enable(u8 *obj);
extern void moby_nav_target_init(void *key, void *arg1, void *arg2, f32 x, f32 y);

typedef int u128 __attribute__((mode(TI)));

// Reset the object's timers and state, start the common updates, then set two timed values.
void hover_drone_reset(u8 *arg0) {
    u8 *s1 = *(u8 **)(arg0 + 0xAC);

    s1[0x616] = 0;
    *(s16 *)(s1 + 0x5E4) = 0;
    *(u128 *)(s1 + 0x590) = *(u128 *)(arg0 + 0x10);
    *(s32 *)(s1 + 0x604) = 0;
    *(f32 *)(s1 + 0x600) = func_L00_005E61D0();
    *(s16 *)(s1 + 0x5EA) = -1;
    hover_drone_read_loadout(arg0);
    moby_nav_target_init(arg0, arg0 + 0x10, 0x8000, 1.0f, 4.0f);
    moby_unit_enable(arg0);
    if (s1[0x60D] != 0) {
        hover_drone_place_at_start(arg0);
        moby_set_state_level(arg0, 2, 2);
    } else {
        func_L01_004B76B8(arg0);
        moby_set_state_level(arg0, 0x12, 6);
    }
    joint_layer_update(arg0, s1 + 0x490, 1, 0.03f, 0.3f);
    joint_layer_update(arg0, s1 + 0x510, 2, 0.03f, 0.3f);
}
