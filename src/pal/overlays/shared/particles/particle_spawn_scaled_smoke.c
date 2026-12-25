#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *D_00276848[];

extern u8 *func_00491450(s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern s32 color_from_floats(f32 r, f32 g, f32 b, f32 a);
extern s32 func_001633D8(void);

u8 *particle_spawn_scaled_smoke(u128 *pos, u128 *dir, u8 kind, s32 arg3, u8 size, s32 arg5)
{
    u8 *p = func_00491450(0x28);
    u8 *vars;
    f32 r;

    if (p != NULL) {
        *(u128 *)(p + 0x10) = *pos;
        vars = p + 0x20;
        *(u128 *)(p + 0x20) = *dir;
        *(s32 *)(p + 4) = color_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        p[1] = 0;
        p[9] = ((arg5 >> 5) << 4) + 4;
        p[3] = 0x44;
        r = func_00472F70();
        *(f32 *)(vars + 0x10) = r;
        p[8] = (s32)(r * 256.0f);
        p[2] = D_00276848[0][func_001633D8() & 7];
        vars[0x19] = size;
        vars[0x18] = kind;
        *(s16 *)(vars + 0x14) = 0;
        *(s16 *)(vars + 0x16) = 0;
        if (kind < 5) {
            f32 s = (f32)vars[0x19] * 0.03125f;
            *(f32 *)(p + 0xC) = func_00472EB8(s * 21000.0f, s * 30000.0f);
            *(s16 *)(p + 0xA) = 15 - func_001633D8() % 12;
        } else {
            *(f32 *)(p + 0xC) = (f32)vars[0x19] * 0.03125f * 30000.0f;
            *(s16 *)(p + 0xA) = 15;
        }
        *(s32 *)(vars + 0x1C) = arg3;
    }
    return p;
}
