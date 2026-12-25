#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

f32 joint_transform_valid = 0.13f;
f32 D_00220FFC = 0.125f;
f32 D_002210A8 = 60.0f;
f32 D_0022100C = 64.0f;
f32 D_00221010 = 64.0f;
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
extern u64 func_00448F98(s32, s32);
extern void draw_sprite_float(f32, f32, f32, f32, s32, s32, s32, s32, u64, u64);

f32 D_00221048 = 1.0f;

extern const s32 D_003D4E78[];
extern const s32 D_00221050[];
extern s8 D_002126B8[];
extern char D_00355A00[][32];

extern s32 func_0054D5A8(u32);
extern void font_draw_scaled(f32, f32, u64, const char *, f32, s32);

/* Draws two headed groups of icons: a 2 by 4 grid showing those whose unlock bit is set, and a 2
   by 2 grid showing those whose D_002126B8 byte is positive. */
void loading_screen_icons_draw(void)
{
    s32 images[2][4];
    s32 i, j, k;
    f32 w, h, dx, dy, x, y, row, left;

    D_0022100C = D_00220FFC * (f32)screen_info[0];
    D_00221010 = D_00220FFC * (f32)screen_info[1];
    w = (f32)screen_info[0] * 0.045f;
    h = (f32)screen_info[1] * 0.045f;
    y = D_00221010 * 5.75f;
    memcpy(images, D_003D4E78, sizeof(images));
    {
        u8 unlocked[2][4] = {
            { func_0054D5A8(2), func_0054D5A8(3), func_0054D5A8(4), func_0054D5A8(5) },
            { func_0054D5A8(6), func_0054D5A8(7), func_0054D5A8(8), func_0054D5A8(15) }
        };

        font_draw_scaled(100.0f, y, (s32)0x80808080, D_00355A00[0], D_00221048, -1);
        y += h;
        dx = D_0022100C * 0.125f;
        dy = D_00221010 * 0.125f;
        for (i = 0; i < 2; i++) {
            x = 100.0f;
            row = y + (f32)i * (dy + h);
            for (j = 0; j < 4; j++) {
                if (unlocked[i][j]) {
                    draw_sprite_float(x, row, w, h, 0, 0, 32, 32, 0x80D6CBBEULL, func_00448F98(images[i][j], 1));
                }
                x += dx + w;
            }
        }
        {
            s32 icons[2][2];
            memcpy(icons, D_00221050, sizeof(icons));
            {
                u8 owned[2][2] = {
                    { D_002126B8[2] > 0, D_002126B8[0] > 0 },
                    { D_002126B8[1] > 0, D_002126B8[3] > 0 }
                };

                left = D_0022100C * 4.75f;
                y = D_00221010 * 5.75f;
                font_draw_scaled(left, y, (s32)0x80808080, D_00355A00[1], D_00221048, -1);
                y += h;
                for (k = 0; k < 2; k++) {
                    x = left + dx;
                    row = y + (f32)k * (dy + h);
                    for (j = 0; j < 2; j++) {
                        if (owned[k][j]) {
                            draw_sprite_float(x, row, w, h, 0, 0, 32, 32, 0x80D6CBBEULL, func_00448F98(icons[k][j], 1));
                        }
                        x += dx + w;
                    }
                }
            }
        }
    }
}
