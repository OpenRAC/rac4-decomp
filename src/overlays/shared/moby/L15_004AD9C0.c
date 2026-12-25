#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern void func_L15_004ADB18(void);
extern f32 angle_add(f32, f32);
extern void func_L15_004ADC10(u8 *);
extern s32 func_L15_004ADB68(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void shot_explosion_spawn(u8 *);
extern void moby_delete(u8 *);

/* Turns the object slowly; once all its linked mobys report done it waits the first delay in
   seconds, hides itself, and deletes itself after the second delay. */
void func_L15_004AD9C0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (*(u8 *)(moby + 0x20) == 0) {
        func_L15_004ADB18();
    }
    *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 0.0043633235f);
    func_L15_004ADC10(moby);

    switch (*(u8 *)(moby + 0x20)) {
    case 1:
        if (func_L15_004ADB68(moby) != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        *(u16 *)(moby + 0x6A) += 1;
        if (*(u16 *)(moby + 0x6A) >= (s32)((f32)*(s32 *)(vars + 0x80) * 60.0f)) {
            shot_explosion_spawn(moby);
            *(u8 *)(moby + 0x31) = 0;
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) |= 1;
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        *(u16 *)(moby + 0x6A) += 1;
        if (*(u16 *)(moby + 0x6A) >= (s32)((f32)*(s32 *)(vars + 0x84) * 60.0f)) {
            moby_delete(moby);
        }
        break;
    }
}
