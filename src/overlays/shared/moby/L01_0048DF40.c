#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern f32 *func_00476690(void *);
extern s32 func_00476660(void *);
extern s32 moby_handle_hit(void *);
extern void func_L01_005A24D0(void *, s32);
extern void func_00484710(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_L00_005F15B8(void *);
extern void func_005A85F8(void *, s32, s32);
extern s32 func_L01_005A2F40(void *, void *);
extern void func_L01_005A1B38(void *);
extern void moby_update_tint(void *, s32);

/* Keeps a moby in step with the second moby its pvars link to: flashes it when the linked one
   loses health, and runs the death handling at zero. Returns 1 when the link can no longer be
   used. */
s32 func_L01_0048DF40(u8 *moby, u8 *pvars) {
    f32 *health;
    f32 old_health;
    u8 *linked;

    if (*(u8 **)(pvars + 0x170) == NULL) {
        return moby[0x20] != 1;
    }
    health = func_00476690(*(u8 **)(pvars + 0x170));
    if (health == NULL) {
        return 1;
    }
    if (func_00476660(*(u8 **)(pvars + 0x170)) == 0) {
        return 1;
    }
    old_health = *health;
    if (moby_handle_hit(*(u8 **)(pvars + 0x170)) != 0 || *health < old_health) {
        func_L01_005A24D0(moby, 0xF0);
    }
    if (*health <= 0.0f) {
        func_00484710(*(u8 **)(pvars + 0x170), -1, 0);
        moby_set_state(moby, 5, 4);
    }
    linked = *(u8 **)(pvars + 0x170);
    if (((*(u64 *)(linked + 0x30) & ((u64)0x8208 << 29)) != ((u64)0x8200 << 23) || *(s32 *)(linked + 0x98) != 0) &&
        *health > 0.0f) {
        func_L00_005F15B8(linked);
        func_005A85F8(moby, 5, -1);
    }
    if (*(s32 *)(pvars + 0x60) != 0 && func_L01_005A2F40(moby, pvars + 0x50) != 0) {
        pvars[0x1D6] = 1;
        *(u128 *)(pvars + 0xD60) = *(u128 *)(pvars + 0x50);
    }
    func_L01_005A1B38(moby);
    moby_update_tint(*(u8 **)(pvars + 0x170), 0);
    return 0;
}
