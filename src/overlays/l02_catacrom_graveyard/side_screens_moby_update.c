/* cflags: -G16 */
#include "common.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern f32 rand_range(f32 low, f32 high);
extern void moby_scroll_glow_queue(void *self);
extern void callback_list_append(void *list, void *callback, void *arg);
extern void moby_side_screens_draw(void *self);
extern s32 game_state;
extern void *draw_callbacks;

extern u8 D_0039D540[];
u8 *side_screens_glow_points = D_0039D540;
s32 side_screens_near_color = 0x7F804020;
s32 side_screens_far_color = 0x804020;
f32 side_screens_strip_widths[4] = { 0.5f, 0.5f, 0.5f, 0.5f };
f32 side_screens_strip_heights[4] = { 3.0f, 3.0f, 3.0f, 3.0f };
f32 side_screens_particle_sizes[4] = { 2.0f, 2.0f, 2.0f, 2.0f };

#define FIELD(p, t, n) (*(t *)((u8 *)(p) + (n)))

// On first call fill the extension's fields and pick two random phases; set or clear the
// visibility flags by game mode, register the callback when visible, then advance both
// phases and wrap them past 1.0.
void side_screens_moby_update(u8 *self) {
    u8 *ext = FIELD(self, u8 *, 0xAC);
    s32 i;
    s32 j;
    f32 *src;
    f32 *dst;

    if (self[0x20] == 0) {
        self[0x20] = 1;
        FIELD(ext, f32 *, 0x14) = side_screens_strip_widths;
        FIELD(ext, f32 *, 0x10) = side_screens_strip_heights;
        FIELD(ext, s32, 0xC) = 4;
        FIELD(ext, u8 *, 0x4) = side_screens_glow_points;
        FIELD(ext, s32, 0x18) = side_screens_near_color;
        FIELD(ext, s32, 0x1C) = side_screens_far_color;
        FIELD(ext, f32 *, 0x8) = side_screens_particle_sizes;
        FIELD(ext, s32, 0x0) = 0;
        FIELD(ext, s32, 0x20) = side_screens_near_color;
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

    moby_scroll_glow_queue(self);

    if (self[0x31] != 0) {
        callback_list_append(&draw_callbacks, (void *)moby_side_screens_draw, self);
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
