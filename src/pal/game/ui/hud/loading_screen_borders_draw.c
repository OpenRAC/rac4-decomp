#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

f32 joint_transform_valid = 0.13f;
f32 D_0022109C = 0.125f;
f32 D_002210A8 = 60.0f;
f32 D_002210AC = 64.0f;
f32 D_002210B0 = 64.0f;
f32 D_002210B4 = 0.0f;
f32 D_002210B8 = 15.0f;
f32 D_002210C0 = 375.0f;
f32 D_002210C4 = 60.0f;
u64 dying_moby_count = 0xFFFFFFFF803C3C3CULL;

extern f32 D_0022220C;
extern s32 screen_info[];
extern const s32 D_003D4E78[];
extern const s32 D_003D4E98[];

extern void *memcpy(void *, const void *, u32);
extern void func_004E88B8(s32, u64, s32);
extern u64 func_004495D8(s32, s32);
extern void draw_sprite_float(f32, f32, f32, f32, s32, s32, s32, s32, u64, u64);

/* Draws a strip of eight textured tiles across the top of the screen and another across the
   bottom. */
void loading_screen_borders_draw(void)
{
    u64 color = dying_moby_count;
    s32 first[8];
    s32 second[8];
    s32 i;

    func_004E88B8(0x42, 0x8000000044ULL, 0);
    func_004E88B8(0x47, 0x3004B, 0);
    D_002210AC = D_0022109C * (f32)screen_info[0];
    D_002210B0 = D_0022109C * (f32)screen_info[1];
    D_0022220C = joint_transform_valid * (f32)screen_info[0] * 0.96f;
    memcpy(first, D_003D4E78, sizeof(first));
    for (i = 0; i < 8; i++) {
        D_002210B4 = (f32)i * D_002210AC;
        draw_sprite_float(D_002210B4, D_002210B8, D_0022220C, D_002210C4,
                      0, 0, 0x40, 0x40, color, func_004495D8(first[i], 1));
    }
    memcpy(second, D_003D4E98, sizeof(second));
    for (i = 0; i < 8; i++) {
        D_002210B4 = (f32)i * D_002210AC;
        draw_sprite_float(D_002210B4, D_002210C0, D_0022220C, D_002210A8,
                      0, 0, 0x40, 0x40, color, func_004495D8(second[i], 1));
    }
}

f32 D_002210E8 = 1.0f;

extern const s32 D_003D4EB8[];
extern const s32 D_002210F0[];
extern s8 D_00212738[];
extern char D_00355A00[][32];

extern s32 func_0054D5A8(u32);
extern void font_draw_scaled(f32, f32, u64, const char *, f32, s32);

/* Draws two headed groups of icons: a 2 by 4 grid showing those whose unlock bit is set, and a 2
   by 2 grid showing those whose D_00212738 byte is positive. */
void loading_screen_icons_draw(void)
{
    s32 images[2][4];
    s32 i, j, k;
    f32 w, h, dx, dy, x, y, row, left;

    D_002210AC = D_0022109C * (f32)screen_info[0];
    D_002210B0 = D_0022109C * (f32)screen_info[1];
    w = (f32)screen_info[0] * 0.045f;
    h = (f32)screen_info[1] * 0.045f;
    y = D_002210B0 * 5.75f;
    memcpy(images, D_003D4EB8, sizeof(images));
    {
        u8 unlocked[2][4] = {
            { func_0054D5A8(2), func_0054D5A8(3), func_0054D5A8(4), func_0054D5A8(5) },
            { func_0054D5A8(6), func_0054D5A8(7), func_0054D5A8(8), func_0054D5A8(15) }
        };

        font_draw_scaled(100.0f, y, (s32)0x80808080, D_00355A00[0], D_002210E8, -1);
        y += h;
        dx = D_002210AC * 0.125f;
        dy = D_002210B0 * 0.125f;
        for (i = 0; i < 2; i++) {
            x = 100.0f;
            row = y + (f32)i * (dy + h);
            for (j = 0; j < 4; j++) {
                if (unlocked[i][j]) {
                    draw_sprite_float(x, row, w, h, 0, 0, 32, 32, 0x80D6CBBEULL, func_004495D8(images[i][j], 1));
                }
                x += dx + w;
            }
        }
        {
            s32 icons[2][2];
            memcpy(icons, D_002210F0, sizeof(icons));
            {
                u8 owned[2][2] = {
                    { D_00212738[2] > 0, D_00212738[0] > 0 },
                    { D_00212738[1] > 0, D_00212738[3] > 0 }
                };

                left = D_002210AC * 4.75f;
                y = D_002210B0 * 5.75f;
                font_draw_scaled(left, y, (s32)0x80808080, D_00355A00[1], D_002210E8, -1);
                y += h;
                for (k = 0; k < 2; k++) {
                    x = left + dx;
                    row = y + (f32)k * (dy + h);
                    for (j = 0; j < 2; j++) {
                        if (owned[k][j]) {
                            draw_sprite_float(x, row, w, h, 0, 0, 32, 32, 0x80D6CBBEULL, func_004495D8(icons[k][j], 1));
                        }
                        x += dx + w;
                    }
                }
            }
        }
    }
}
