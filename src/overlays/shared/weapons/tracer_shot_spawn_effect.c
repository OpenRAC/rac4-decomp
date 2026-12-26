/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern void func_L00_0056F648(u128, s32, s32, s32, s32, s32, s32, s32,
    f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u128);
extern u128 D_222B50[];

// Calls the entry with a position quadword, mode values, colours and a quadword from D_222B50.
void tracer_shot_spawn_effect(u128 *arg0) {
    func_L00_0056F648(*arg0, 0, 5, 5, 5, 5, 5, 0, 0.45f, 0.0f, 0.0f, 0.0f,
        0, 1, 1, 0, 0, 1, 0x800, 0, 0x38D024, 0x38D024, 0x38D024, 0x38D024, 0x38D024, 0x38D024,
        0x7F38D024, 0x2838D024, 0x38D024, 0, 0, 0,
        D_222B50[0]);
}
