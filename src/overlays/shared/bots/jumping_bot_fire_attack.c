#include "common.h"
#include "names/levels.h"

/* Fetch two vectors (kinds 0 and 1) for the object and pass them, with the byte at +0x288 of the linked object (offset by the halfword at +0x4FE) converted to float, to `jumping_bot_sweep_blade_hit`. */
typedef int u128 __attribute__((mode(TI)));
extern void func_L00_005DE048(void *, s32, void *);
extern void jumping_bot_sweep_blade_hit(void *, u128, u128, f32);

/* Fires the current attack from the moby's two joint points, with the strength read from the
   byte at vars+0x288 plus the attack number. */
void jumping_bot_fire_attack(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    s16 attack = *(s16 *)(vars + 0x4FE);
    f32 strength = (f32)(vars + attack)[0x288];
    u128 joint0;
    u128 joint1;

    func_L00_005DE048(moby, 0, &joint0);
    func_L00_005DE048(moby, 1, &joint1);
    jumping_bot_sweep_blade_hit(moby, joint0, joint1, strength);
}
