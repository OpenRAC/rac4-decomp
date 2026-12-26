/* cflags: @divpad -fno-gcse */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Point;

typedef struct {
    f32 u;
    f32 v;
} Uv;

extern s32 screen_info[];
u32 screen_draw_depth = 0xFFFFFF;
extern s32 D_00221248;
extern s32 display_list_cursor;
extern void gui_clip_get_screen_bounds(s32 *, s32 *, s32 *, s32 *);
extern void viewport_get_rect(s32, s32 *, s32 *, s32 *, s32 *);
extern void quad_points_plane_coords(Point *, Point *, Uv *);

/* Draw a textured four-cornered shape over its rectangle of the screen, in strips of 32 pixels. */
void draw_screen_quad_strips(f32 *corner_coords, s32 *color_in, u64 tex0) {
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    s32 originX;
    s32 originY;
    s32 a;
    s32 b;

    gui_clip_get_screen_bounds(&left, &right, &top, &bottom);
    viewport_get_rect(D_00221248, &originX, &originY, &a, &b);
    left -= originX;
    right -= originX;
    top -= originY;
    bottom -= originY;
    {
        Uv uv[4];
        Point corners[4] = {{corner_coords[0], corner_coords[1], 1.0f}, {corner_coords[2], corner_coords[3], 1.0f}, {corner_coords[4], corner_coords[5], 1.0f}, {corner_coords[6], corner_coords[7], 1.0f}};
        Point points[4] = {{left, top, 1.0f}, {right, top, 1.0f}, {left, bottom, 1.0f}, {right, bottom, 1.0f}};
        s32 color;
        u64 *start;
        u64 *p;
        s32 x;
        s32 width;
        s32 columns;
        s32 count;
        s32 gx;
        s32 total;
        s32 i;
        f32 part;
        f32 u0;
        f32 v0;
        f32 u1;
        f32 v1;
        f32 du0;
        f32 dv0;
        f32 du1;
        f32 dv1;
        u32 size;

        quad_points_plane_coords(corners, points, uv);
        color = *color_in;
        start = p = (u64 *)(display_list_cursor + 0x10);
        *p++ = (0xD000ULL << 46) | 1;
        *p++ = 0x16;
        *p++ = tex0;
        *p++ = color | (0xFE00ULL << 46);
        *p++ = 0x54;
        *p++ = 0;
        width = right - left;
        x = left;
        columns = width >> 5;
        part = (f32)(columns << 5) / (f32)width;
        u0 = uv[0].u;
        v0 = uv[0].v;
        u1 = uv[2].u;
        v1 = uv[2].v;
        du0 = (uv[1].u - u0) * part / columns;
        dv0 = (uv[1].v - v0) * part / columns;
        du1 = (uv[3].u - u1) * part / columns;
        dv1 = (uv[3].v - v1) * part / columns;
        count = columns + 1;
        total = count * 2;
        if (width & 0x1F)
            total = count * 2 + 2;
        *p++ = total | (0x9000ULL << 46);
        *p++ = 0x52;
        for (i = 0; i <= columns; i++) {
            gx = x << 4;
            x += 32;
            ((f32 *)p)[0] = u0;
            ((f32 *)p)[1] = v0;
            p++;
            u0 += du0;
            v0 += dv0;
            *p++ = (u64)(gx + screen_info[4] - 8) | ((u64)((top << 4) + screen_info[5] - 8) << 16) | ((u64)screen_draw_depth << 32);
            ((f32 *)p)[0] = u1;
            ((f32 *)p)[1] = v1;
            p++;
            u1 += du1;
            v1 += dv1;
            *p++ = (u64)(gx + screen_info[4] - 8) | ((u64)((bottom << 4) + screen_info[5] - 8) << 16) | ((u64)screen_draw_depth << 32);
        }
        if (width & 0x1F) {
            ((f32 *)p)[0] = uv[1].u;
            ((f32 *)p)[1] = uv[1].v;
            p++;
            *p++ = (u64)((right << 4) + screen_info[4] - 8) | ((u64)((top << 4) + screen_info[5] - 8) << 16) | ((u64)screen_draw_depth << 32);
            ((f32 *)p)[0] = uv[3].u;
            ((f32 *)p)[1] = uv[3].v;
            p++;
            *p++ = (u64)((right << 4) + screen_info[4] - 8) | ((u64)((bottom << 4) + screen_info[5] - 8) << 16) | ((u64)screen_draw_depth << 32);
        }
        *p++ = (0x8000ULL << 45) | 0x8001;
        *p++ = 0xE;
        *p++ = 0;
        *p++ = 0x3F;
        size = (s32)p - (s32)start;
        size >>= 4;
        *(u32 *)(display_list_cursor + 0) = size | 0x10000000;
        *(u32 *)(display_list_cursor + 4) = 0;
        *(u32 *)(display_list_cursor + 8) = 0;
        *(u32 *)(display_list_cursor + 12) = size | 0x50000000;
        size <<= 4;
        size += 0x10;
        display_list_cursor += size;
    }
}
