#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern f32 *moby_get_damage_vars(void *);
extern s32 moby_get_reaction_vars(void *);
extern s32 moby_handle_hit(void *);
extern void moby_start_hit_flash(void *, s32);
extern void moby_start_death(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void frame_queue_push(void *);
extern void func_005A85F8(void *, s32, s32);
extern s32 func_L01_005A2F40(void *, void *);
extern void target_list_update(void *);
extern void moby_update_tint(void *, s32);

/* Keeps a moby in step with the second moby its pvars link to: flashes it when the linked one
   loses health, and runs the death handling at zero. Returns 1 when the link can no longer be
   used. */
s32 moby_sync_linked_health(u8 *moby, u8 *pvars) {
    f32 *health;
    f32 old_health;
    u8 *linked;

    if (*(u8 **)(pvars + 0x170) == NULL) {
        return moby[0x20] != 1;
    }
    health = moby_get_damage_vars(*(u8 **)(pvars + 0x170));
    if (health == NULL) {
        return 1;
    }
    if (moby_get_reaction_vars(*(u8 **)(pvars + 0x170)) == 0) {
        return 1;
    }
    old_health = *health;
    if (moby_handle_hit(*(u8 **)(pvars + 0x170)) != 0 || *health < old_health) {
        moby_start_hit_flash(moby, 0xF0);
    }
    if (*health <= 0.0f) {
        moby_start_death(*(u8 **)(pvars + 0x170), -1, 0);
        moby_set_state(moby, 5, 4);
    }
    linked = *(u8 **)(pvars + 0x170);
    if (((*(u64 *)(linked + 0x30) & ((u64)0x8208 << 29)) != ((u64)0x8200 << 23) || *(s32 *)(linked + 0x98) != 0) &&
        *health > 0.0f) {
        frame_queue_push(linked);
        func_005A85F8(moby, 5, -1);
    }
    if (*(s32 *)(pvars + 0x60) != 0 && func_L01_005A2F40(moby, pvars + 0x50) != 0) {
        pvars[0x1D6] = 1;
        *(u128 *)(pvars + 0xD60) = *(u128 *)(pvars + 0x50);
    }
    target_list_update(moby);
    moby_update_tint(*(u8 **)(pvars + 0x170), 0);
    return 0;
}
