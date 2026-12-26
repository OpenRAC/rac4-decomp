#include "ee_masks.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    vu0_q position, velocity;
    f32 size, scale, speed, angle;
    s32 kind, pad, flags, life, total;
    u8 *owner;
    u8 tail[8];
} Entry;
extern Entry hero_light_burst_motes[64];
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_angle_pal(void);
extern f32 rand_range_signed_pal(f32, f32);

void hero_light_burst_spawn_mote(u8 *owner, vu0_q *pos, s32 kind) {
    Entry *p;
    s32 *count = *(s32 **)(owner + 0xAC);
    p = hero_light_burst_motes;
    do {
        if (!p->owner) {
            p->kind = kind;
            p->owner = owner;
            p->position = *pos;
            p->flags = ee_set_flag(0, 23);
            qzero_r(&p->velocity);
            p->size = rand_range_pal(0.1f, 0.3f);
            p->scale = rand_range_pal(0.4f, 0.5f);
            p->total = p->life = (5 * rand_int_pal(25, 40) + 2) / 6;
            p->angle = rand_angle_pal();
            p->speed = rand_range_signed_pal(180.0f, 360.0f) * 0.0174532924f * 0.0200000014f;
            ++*count;
            break;
        }
    } while ((s32)++p < (s32)(hero_light_burst_motes + 64));
}
