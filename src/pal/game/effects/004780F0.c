#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"

typedef int u128 __attribute__((mode(TI)));
typedef u128 Quadword;

typedef struct {
    s32 v[6];
} Tbl;

typedef struct {
    u8 pad00[0x20];
    f32 f20;
    f32 f24;
    f32 f28;
} Desc;

extern void explosion_dome_spawn(void *, u128 *, u128 *, f32, s32, s32, s32, s32, s32);
extern char *func_004149F0(const char *descriptor, const Quadword *position, u32 value, const Quadword *optional);
extern s32 func_00472E40(s32 a0);
extern s32 func_00472E70(s32 a0, s32 a1);
extern f32 func_00472EB8(f32 a0, f32 a1);
extern void func_004927B8(u128 *, u128 *, s32, s32, f32, s32, s32, f32, s32, s32);
extern s32 func_004E2EF0(s32 arg0, s32 arg1, void *arg2);
extern Tbl D_003D0E20[];
extern Tbl D_003D0E38[];
extern Desc D_003D8510[];

/* Spawns three sparks at a position and, for a moby, two explosion domes and a sound. A nonzero
   radius also starts an area effect of that size, or of size 13 when negative. */
void func_004780F0(u8 *moby, u128 position, s32 sound_id, f32 scale, f32 radius) {
    Tbl a;
    Tbl b;
    u128 vec[2];
    s32 i;

    vec[0] = position;
    qzero_r(&vec[1]);
    for (i = 2; i >= 0; i--) {
        f32 speed = func_00472EB8(8.0f, 10.0f) * 0.020000001f;
        a = D_003D0E20[0];
        b = D_003D0E38[0];
        func_004927B8(&vec[0], &vec[1], a.v[func_00472E40(6)], b.v[func_00472E40(6)], scale * 400000.0f,
                      func_00472E70(0xC, 0x11), func_00472E70(0x15, 0x19), speed * scale, 0, 0);
    }
    if (moby != NULL) {
        explosion_dome_spawn(moby, &vec[0], &vec[1], scale * 4.0f, 0x11, 0x7F, 0x40, 0, 0x30);
        explosion_dome_spawn(moby, &vec[0], &vec[1], scale * 3.0f, 0x18, 0x60, 0x20, 0, 0x20);
        if (moby[0x20] != 0xFE) {
            if (moby[0x20] != 0xFD && sound_id != -1) {
                func_004E2EF0(sound_id, 0, moby);
            }
        }
    }
    if (radius != 0.0f) {
        if (radius > 0.0f) {
            D_003D8510[0].f24 = radius;
            D_003D8510[0].f28 = radius;
            D_003D8510[0].f20 = radius;
        } else {
            D_003D8510[0].f24 = 13.0f;
            D_003D8510[0].f28 = 13.0f;
            D_003D8510[0].f20 = 13.0f;
        }
        func_004149F0((const char *)D_003D8510, &vec[0], 0, 0);
    }
}
