/* cflags: -O2 -G8 -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q offset;
    u8 pad10[0x10];
    f32 size;
    f32 halo_size;
    u8 pad28[4];
    f32 roll;
    u8 pad30[4];
    s32 opacity;
    s32 halo_color;
    u8 pad3C[8];
    void *owner;
    u8 pad48[8];
} LightBurstMote;

extern LightBurstMote hero_light_burst_motes[64];
extern void draw_camera_facing_sprite(vu0_q pos, f32 radius, s32 color, s32 alpha, s32 a3, s32 a4, f32 f13, f32 depth);

/* For each of the 64 slots of `hero_light_burst_motes` owned by `owner`, calls `draw_camera_facing_sprite` twice at the slot position plus an offset read through the owner. */
void hero_light_burst_draw_motes(u8 *owner)
{
    u8 *data = *(u8 **)(owner + 0xAC);
    s32 i;
    vu0_q pos;

    for (i = 0; i < 64; i++) {
        LightBurstMote *p = &hero_light_burst_motes[i];

        if (p->owner == owner) {
            __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(p->offset), "j"(*(vu0_q *)(*(u8 **)(*(u8 **)(data + 0x1C) + 0x2EF0) + 0x10)));
            draw_camera_facing_sprite(pos, p->size, 0x7F7F7F, p->opacity, 0x31, 2, p->roll, 0.001f);
            draw_camera_facing_sprite(pos, p->halo_size, p->halo_color, p->opacity >> 1, 0x31, 2, p->roll, 0.001f);
        }
    }
}
