/* cflags: @divpad */
/* C from the PAL source 004532C0.c) (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"

typedef struct {
    s32 color;
    s32 color2;
    u8 end;
    u8 pad9[3];
    s32 gap;
    u8 pad10[0x30];
} RibbonPointHead;

extern s32 rand_int(s32, s32);
extern s32 color_mix(s32, s32, f32);
extern f32 rand_range(f32, f32);
extern void ribbon_group_update(s32, s32 *, s32, s32, s32, s32);

/* Sets up a ribbon group with random starting count and default scales, colors the points of
   each ribbon along two gradients with random brightness, then updates the group. */
void ribbon_group_init(s32 arg0, s32 *group, s32 point_count, s32 start_color, s32 start_color2, s32 end_color, s32 end_color2) {
    s32 j;
    s32 i;
    RibbonPointHead *points;
    s32 a;
    s32 b;
    s32 *list;
    s32 *p;

    group[0] = 0x32;
    group[1] = rand_int(0, 0x32);
    group[2] = 3;
    *(f32 *)((u8 *)group + 0x90) = 2.0f;
    group[3] = 0;
    *(f32 *)((u8 *)group + 0x94) = 1.1f;
    *(f32 *)((u8 *)group + 0xA0) = 1.1f;
    group[0x98 / 4] = 0;
    group[0x9C / 4] = 0;
    j = 0;
    if (group[0xA4 / 4] > 0) {
        list = group + 4;
        do {
            p = &list[j];
            points = (RibbonPointHead *)*p;
            for (i = 0; i < point_count; i++) {
                f32 t = (f32)i / (f32)(point_count - 1);
                a = color_mix(start_color, end_color, t);
                b = color_mix(start_color2, end_color2, t);
                points[i].color = color_mix(a & 0xFF000000, a, rand_range(1.0f, 1.15f));
                points[i].color2 = color_mix(b & 0xFF000000, b, rand_range(1.0f, 1.15f));
                points[i].end = 1;
                points[i].gap = 0;
            }
            j++;
        } while (j < group[0xA4 / 4]);
    }
    ribbon_group_update(arg0, group, point_count, 0, 1, 0);
}
