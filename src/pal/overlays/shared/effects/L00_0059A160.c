/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Data;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Data *data;
    u8 pad28[0x70 - 0x28];
    f32 size;
} Moby;

typedef struct {
    u8 pad0[0x74];
    s32 frame;
    u8 pad78[0x1F0 - 0x78];
    Moby *right;
    Moby *left;
} Scene;

s32 D_L00_0021E338 = 0xffffffff;
extern vu0_q D_L00_0021E310;
struct {
    vu0_q *value;
} D_L00_0021E320 = { &D_L00_0021E310 };
extern Scene D_L00_0023BF00;
extern f32 math_sin(f32);
extern s32 func_00454480(s32, s32, f32);
extern s32 func_00472E40(s32);
extern void func_00479EB8(void *, s32);
extern void func_004F3640(s32);
extern void func_L00_00687F28(s32);
extern s32 func_L00_00687F88(s32);

/* Lights the two lamps of a scene by its frame: they flicker, then pulse with a sound, then stay on. */
void func_L00_0059A160(void)
{
    Moby *left, *right;
    s32 color;

    if (D_L00_0023BF00.frame == D_L00_0021E338) {
        return;
    }
    D_L00_0021E338 = D_L00_0023BF00.frame;
    left = D_L00_0023BF00.left;
    right = D_L00_0023BF00.right;
    if (D_L00_0023BF00.frame >= 0x87 && D_L00_0023BF00.frame < 0xA7) {
        if (D_L00_0023BF00.frame == 0xA2) {
            func_004F3640(2);
        }
        color = func_00472E40(5) != 0 ? 0x80808080 : 0x20202020;
        func_00479EB8(left, color);
        func_00479EB8(right, color);
    } else if (D_L00_0023BF00.frame >= 0xA7 && D_L00_0023BF00.frame < 0x13D) {
        if (func_L00_00687F88(5) == 0) {
            func_004F3640(5);
        }
        color = func_00454480(0x502020FF, 0x50202020,
                              (math_sin((f32)(D_L00_0023BF00.frame % 25) / 25.0f * 2.0f * 3.1415927f - 3.1415927f) + 1.0f) * 0.5f);
        func_00479EB8(left, color);
        func_00479EB8(right, color);
    } else if (D_L00_0023BF00.frame >= 0x13D) {
        if (func_L00_00687F88(5) != 0) {
            func_L00_00687F28(5);
        }
        func_00479EB8(left, 0x50406040);
        func_00479EB8(right, 0x50406040);
    }
    left->size = left->data->f24 * 5.0f;
    left->position = vu0_add_xyz(left->position, *D_L00_0021E320.value);
}
