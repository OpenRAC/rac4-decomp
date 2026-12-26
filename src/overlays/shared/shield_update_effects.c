#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_L00_005DE048(void *, s32, void *);
extern void shield_arcs_draw(void *);
extern void shield_shell_draw(void *);
extern void shield_trails_update(void *);
extern s32 shield_can_stay_active(void *, f32);
extern f32 shield_get_points(void);
extern s32 game_state;
extern s32 shield_zap_count;

// When idle (`game_state` == 0), test the object and run its three update steps.
void shield_update_effects(void *object) {
    u8 *sub;

    if (game_state == 0) {
        sub = *(u8 **)((u8 *)object + 0xAC);
        if (shield_can_stay_active(object, shield_get_points()) != 0 && shield_zap_count != 0x28) {
            func_L00_005DE048(*(void **)(*(u8 **)(sub + 0x40) + 0x2EF0), 10, sub + 0x30);
            shield_arcs_draw(object);
            shield_shell_draw(object);
            shield_trails_update(object);
        }
    }
}
