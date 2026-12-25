/* cflags: -G16 */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern f32 rand_range(f32 low, f32 high);
extern void func_L01_00513E78(void *self);
extern void callback_list_append(void *list, void *callback, void *arg);
extern void moby_side_screens_draw(void *self);
extern s32 game_state;
extern void *D_0022251C;

extern u8 D_0039D540[];
u8 *D_00220E80 = D_0039D540;
s32 D_00220E84 = 0x7F804020;
s32 D_00220E88 = 0x804020;
f32 D_00220E90[4] = { 0.5f, 0.5f, 0.5f, 0.5f };
f32 D_00220EA0[4] = { 3.0f, 3.0f, 3.0f, 3.0f };
f32 D_00220EB0[4] = { 2.0f, 2.0f, 2.0f, 2.0f };

#define FIELD(p, t, n) (*(t *)((u8 *)(p) + (n)))

// On first call fill the extension's fields and pick two random phases; set or clear the
// visibility flags by game mode, register the callback when visible, then advance both
// phases and wrap them past 1.0.
void func_L02_003FFE70(u8 *self) {
    u8 *ext = FIELD(self, u8 *, 0xAC);
    s32 i;
    s32 j;
    f32 *src;
    f32 *dst;

    if (self[0x20] == 0) {
        self[0x20] = 1;
        FIELD(ext, f32 *, 0x14) = D_00220E90;
        FIELD(ext, f32 *, 0x10) = D_00220EA0;
        FIELD(ext, s32, 0xC) = 4;
        FIELD(ext, u8 *, 0x4) = D_00220E80;
        FIELD(ext, s32, 0x18) = D_00220E84;
        FIELD(ext, s32, 0x1C) = D_00220E88;
        FIELD(ext, f32 *, 0x8) = D_00220EB0;
        FIELD(ext, s32, 0x0) = 0;
        FIELD(ext, s32, 0x20) = D_00220E84;
        for (i = 0; i < 2; i++) {
            ((f32 *)(ext + 0x30))[i] = rand_range(0.01f, 0.14f);
        }
    }

    if (game_state == 2) {
        self[0x31] = 0;
        *(u16 *)(self + 0x34) |= 1;
    } else {
        self[0x31] = 1;
        *(u16 *)(self + 0x34) &= ~1;
    }

    func_L01_00513E78(self);

    if (self[0x31] != 0) {
        callback_list_append(&D_0022251C, (void *)moby_side_screens_draw, self);
    }

    src = (f32 *)(ext + 0x30);
    dst = (f32 *)(ext + 0x38);
    for (j = 0; j < 2; j++) {
        f32 v = *dst + *src;
        *dst = v;
        if (v > 1.0f) {
            *dst = v - 1.0f;
        }
        src++;
        dst++;
    }
}
