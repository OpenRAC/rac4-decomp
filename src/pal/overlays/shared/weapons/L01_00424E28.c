#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x30];
    f32 position[0x1B];
    void *owner;
    s32 unkA0;
    u8 padA4[0xC];
} Type1;

s32 D_00221234 = 0;
extern Type1 D_00396410[];
extern s32 D_00223C84;
extern f32 D_00223C88;

extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void draw_billboard(void *, s32, u32, s32, f32, f32, f32);
extern void func_L01_004250A8(void *, Type1 *);

/* For each D_00396410 entry owned by arg0, calls func_L01_004250A8 and, when unkA0 is 0, draws three sprites at its position; then draws two sprites at arg0 + 0x10 sized by D_00223C88, grows D_00223C88 by 0.3 and lowers D_00223C84 by 6, clamped at 0. */
void func_L01_00424E28(u8 *arg0)
{
    s32 i;
    s32 mode = 1;
    u32 color;
    u32 alpha;
    Type1 *entry;
    s32 fade;
    f32 size;
    f32 radius;

    for (i = 0; i < D_00221234; i++) {
        entry = &D_00396410[i];
        if (entry->owner == arg0) {
            func_L01_004250A8(arg0, entry);
            if (entry->unkA0 == 0) {
                size = rand_range(0.125f, 0.25f) * 5.0f;
                draw_billboard(entry->position, 0x39, 0x3F7F0000, 1, size, 1.25f, rand_angle());
                size = rand_range(0.0625f, 0.125f) * 5.0f;
                draw_billboard(entry->position, 0x39, 0x5F7F7F7F, 1, size, 1.24f, rand_angle());
                draw_billboard(entry->position, 0xB, 0x103F0000, 1, rand_range(0.15f, 0.35f) * 5.0f, 1.23f, 0.0f);
            }
        }
    }

    alpha = D_00223C84 << 24;
    color = alpha | 0xFF0032;
    if (mode != 1) {
        if (mode == 2) {
            color = alpha | 0x204080;
        } else if (mode == 3) {
            color = alpha | 0x1040FF;
        }
    }
    draw_billboard(arg0 + 0x10, 0x3D, color, 1, D_00223C88, 0.5f, 0.0f);
    draw_billboard(arg0 + 0x10, 0x3D, color, 1, D_00223C88 * 1.5f, 0.5f, 0.0f);
    radius = D_00223C88 + 0.3f;
    fade = D_00223C84 - 6;
    if (fade < 0) {
        fade = 0;
    }
    D_00223C84 = fade;
    D_00223C88 = radius;
}
