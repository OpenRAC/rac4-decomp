#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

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
extern s32 rand_below(s32 a0);
extern s32 rand_int(s32 a0, s32 a1);
extern f32 rand_range(f32 a0, f32 a1);
extern void func_00491CC0(u128 *, u128 *, s32, s32, f32, s32, s32, f32, s32, s32);
extern s32 sound_play_moby(s32 arg0, s32 arg1, void *arg2);
extern Tbl D_003D0DC0[];
extern Tbl D_003D0DD8[];
extern Desc D_003D84B0[];

/* Spawns three sparks at a position and, for a moby, two explosion domes and a sound. A nonzero
   radius also starts an area effect of that size, or of size 13 when negative. */
void func_004777C8(u8 *moby, u128 position, s32 sound_id, f32 scale, f32 radius) {
    Tbl a;
    Tbl b;
    u128 vec[2];
    s32 i;

    vec[0] = position;
    qzero_r(&vec[1]);
    for (i = 2; i >= 0; i--) {
        f32 speed = rand_range(8.0f, 10.0f) * (1.0f / 60.0f);
        a = D_003D0DC0[0];
        b = D_003D0DD8[0];
        func_00491CC0(&vec[0], &vec[1], a.v[rand_below(6)], b.v[rand_below(6)], scale * 400000.0f,
                      rand_int(0xF, 0x14), rand_int(0x19, 0x1E), speed * scale, 0, 0);
    }
    if (moby != NULL) {
        explosion_dome_spawn(moby, &vec[0], &vec[1], scale * 4.0f, 0x14, 0x7F, 0x40, 0, 0x30);
        explosion_dome_spawn(moby, &vec[0], &vec[1], scale * 3.0f, 0x1D, 0x60, 0x20, 0, 0x20);
        if (moby[0x20] != 0xFE) {
            if (moby[0x20] != 0xFD && sound_id != -1) {
                sound_play_moby(sound_id, 0, moby);
            }
        }
    }
    if (radius != 0.0f) {
        if (radius > 0.0f) {
            D_003D84B0[0].f24 = radius;
            D_003D84B0[0].f28 = radius;
            D_003D84B0[0].f20 = radius;
        } else {
            D_003D84B0[0].f24 = 13.0f;
            D_003D84B0[0].f28 = 13.0f;
            D_003D84B0[0].f20 = 13.0f;
        }
        func_004149F0((const char *)D_003D84B0, &vec[0], 0, 0);
    }
}
