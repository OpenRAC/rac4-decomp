#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x30];
    f32 position[0x1B];
    void *owner;
    s32 unkA0;
    u8 padA4[0xC];
} ArcCloudSlot;

s32 arc_cloud_slot_count = 0;
extern ArcCloudSlot arc_cloud_slots[];
extern s32 arc_cloud_flash_alpha;
extern f32 arc_cloud_flash_size;

extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void draw_billboard(void *, s32, u32, s32, f32, f32, f32);
extern void arc_cloud_draw_arc(void *, ArcCloudSlot *);

/* For each `arc_cloud_slots` entry owned by arg0, calls `arc_cloud_draw_arc` and, when unkA0 is 0, draws three sprites at its position; then draws two sprites at arg0 + 0x10 sized by `arc_cloud_flash_size`, grows `arc_cloud_flash_size` by 0.3 and lowers `arc_cloud_flash_alpha` by 6, clamped at 0. */
void arc_cloud_draw(u8 *arg0)
{
    s32 i;
    s32 mode = 1;
    u32 color;
    u32 alpha;
    ArcCloudSlot *entry;
    s32 fade;
    f32 size;
    f32 radius;

    for (i = 0; i < arc_cloud_slot_count; i++) {
        entry = &arc_cloud_slots[i];
        if (entry->owner == arg0) {
            arc_cloud_draw_arc(arg0, entry);
            if (entry->unkA0 == 0) {
                size = rand_range(0.125f, 0.25f) * 5.0f;
                draw_billboard(entry->position, 0x39, 0x3F7F0000, 1, size, 1.25f, rand_angle());
                size = rand_range(0.0625f, 0.125f) * 5.0f;
                draw_billboard(entry->position, 0x39, 0x5F7F7F7F, 1, size, 1.24f, rand_angle());
                draw_billboard(entry->position, 0xB, 0x103F0000, 1, rand_range(0.15f, 0.35f) * 5.0f, 1.23f, 0.0f);
            }
        }
    }

    alpha = arc_cloud_flash_alpha << 24;
    color = alpha | 0xFF0032;
    if (mode != 1) {
        if (mode == 2) {
            color = alpha | 0x204080;
        } else if (mode == 3) {
            color = alpha | 0x1040FF;
        }
    }
    draw_billboard(arg0 + 0x10, 0x3D, color, 1, arc_cloud_flash_size, 0.5f, 0.0f);
    draw_billboard(arg0 + 0x10, 0x3D, color, 1, arc_cloud_flash_size * 1.5f, 0.5f, 0.0f);
    radius = arc_cloud_flash_size + 0.3f;
    fade = arc_cloud_flash_alpha - 6;
    if (fade < 0) {
        fade = 0;
    }
    arc_cloud_flash_alpha = fade;
    arc_cloud_flash_size = radius;
}
