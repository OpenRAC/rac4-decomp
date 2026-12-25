#include "common.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[4];
} Entry24;

extern s32 D_0021E824;
extern s32 D_0021E828;
extern s32 game_difficulty;
extern u8 D_00171DE0[];
extern Entry24 D_003BD3C8[];
extern s32 func_L01_0064EE58(s32);

/* Returns a per-difficulty factor times the argument, reduced to 0.75 of it in some one- or
   two-player modes where a check of the player passes. */
f32 func_L01_0064EEA8(f32 scale) {
    f32 mult = 1.0f;

    if (D_0021E824 == 0) {
        if ((D_0021E828 == 0 && (D_00171DE0[0] == 0 || func_L01_0064EE58(0) != 0))
            || (D_0021E824 == 0 && D_0021E828 == 1
                && (*(u16 *)D_00171DE0 == 0 || func_L01_0064EE58(0) != 0 || func_L01_0064EE58(1) != 0))) {
            mult = 0.75f;
        }
    }
    return D_003BD3C8[game_difficulty].f1C * scale * mult;
}
