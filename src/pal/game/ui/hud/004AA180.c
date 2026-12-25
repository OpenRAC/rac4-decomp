#include "common.h"

typedef struct {
    char pad[0x98];
    s32 flags;
    f32 f9C;
    char tail[0x18];
} Type1;
extern Type1 D_00308208[];
extern f32 func_004760C0(f32 *value, f32 target, f32 fraction, f32 minimum);
extern u8 func_00498E38(s32 arg0);
extern s32 func_00506BB8(void);

/* Eases a quick select value toward the player's func_00498E38 flag and marks the menu for
   redraw while it moves. */
void func_004AA180(void)
{
    s32 player = func_00506BB8();
    Type1 *menu = (Type1 *)((u32)player * 0xB8 + (u32)D_00308208);
    if (func_004760C0(&menu->f9C, (f32)func_00498E38(player), 0.0f, 0.24000001f) != 0.0f) {
        D_00308208[player].flags |= 0x100;
    }
}
