/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q position;
    vu0_q velocity;
    f32 inner;
    f32 outer;
    f32 f28;
    f32 f2C;
    s32 f30;
    s32 alpha;
    s32 color;
    s32 f3C;
    s32 f40;
    void *owner;
    s32 pad48[2];
} AreaGlow;

s32 area_fx_glow_texture_id = 46;
extern AreaGlow D_00399C90[128];
extern void draw_camera_facing_sprite(vu0_q pos, f32 radius, s32 color, s32 alpha, f32 f13, s32 a3, s32 a4, f32 depth);

/* Draws the two glows of each effect that belongs to the owner, at the effect's offset from it. */
void area_fx_glows_draw(u8 *owner) {
    s32 i;

    for (i = 0; i < 128; i++) {
        AreaGlow *p = &D_00399C90[i];
        if (p->owner == owner) {
            vu0_q base = *(vu0_q *)(owner + 0x10);
            vu0_q position = vu0_add_xyz(p->position, base);
            draw_camera_facing_sprite(position, p->inner, 0x7F7F7F, p->alpha, p->f2C, area_fx_glow_texture_id, 2, 0.001f);
            draw_camera_facing_sprite(position, p->outer, p->color, p->alpha >> 1, p->f2C, area_fx_glow_texture_id, 2, 0.001f);
        }
    }
}
