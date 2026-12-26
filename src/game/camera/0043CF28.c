#include "common.h"
#include "names/game_data.h"

extern s32 cameras_short_view[];
#define D_229C80 (D_229C80_[0])

/* Initializes a field in a global array entry. */
void func_0043CF28(s32 arg0) {
    s32 *base = (s32 *)((u32)&cameras_short + arg0 * 0x470);
    *(s32 *)((u8 *)base + 0x460) = 0;
}
